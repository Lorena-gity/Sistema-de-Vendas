#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <cstring>
#include <iomanip>
#include "Menu.h"
#include "Produto.h"
using namespace std;

void MenuSalgados(Produto** estoque, int& totalProdutos, int& capacidadeAtual, int& numExpansoes) {
	char opcao;

	do {
		cout << "Salgadinhos & Cia";
		cout << "\n==================\n";
		cout << "[P]edir\n";
		cout << "[A]dicionar\n";
		cout << "[E]xcluir\n";
		cout << "[L]istar\n";
		cout << "[S]air";
		cout << "\n==================\n";
		cout << "Opção: ";
		cin >> opcao;
		opcao = toupper(opcao); // convertendo entradas minúsculas
		system("cls"); // limpa a tela antes de executar a ação

		switch (opcao) {
		case 'P':
			Pedir(*estoque, totalProdutos);
			break;
		case 'A':
			Adicionar(estoque, totalProdutos, capacidadeAtual, numExpansoes);
			break;
		case 'E':
			Excluir(estoque, totalProdutos);
			break;
		case 'L':
			Listar(*estoque, totalProdutos);
			break;
		case 'S':
			break; // nada a fazer aqui, o loop irá sair
		default:
			cout << "Opção inválida!\n";
		}

		if (opcao != 'S') { // se não for sair, espera o usuário apertar algo antes de voltar ao menu
			cout << "\nPressione ENTER para voltar ao menu...";
			cin.ignore(); // limpa o buffer
			cin.get(); // espera ENTER
			system("cls"); // limpa a tela quando voltar
		}

	} while (opcao != 'S'); // repete até o usuário digitar 'S'
}

void Pedir(Produto estoque[], int& totalProdutos) {
	char NomeArq[100];
	cout << "\nPedir\n" << "-----\n" << "Arquivo: ";
	cin >> NomeArq;

	ifstream fin(NomeArq); // abrindo arquivo de pedido
	if (!fin) {
		cout << "Erro ao abrir arquivo de pedido!\n"; // encerra se falhar
		return;
	}

	ItemPedido Itens[100]; // lista de itens solicitados
	int TotalItens = 0;
	char lixo[200];
	fin.getline(lixo, 200); // ignora "Super Lanches"
	fin.getline(lixo, 200); // ignora "-------------"

	while (fin >> Itens[TotalItens].Nome >> Itens[TotalItens].QuantidadeSolicitada) { // lendo itens do pedido
		FormatarNomeProduto(Itens[TotalItens].Nome); // padronizando nome lido do arquivo

		bool repetido = false; // verificando se há itens repetidos existentes na lista
		for (int j = 0; j < TotalItens; j++) {
			if (strcmp(Itens[j].Nome, Itens[TotalItens].Nome) == 0) {
				Itens[j].QuantidadeSolicitada += Itens[TotalItens].QuantidadeSolicitada;
				repetido = true;
			}
		}
		if (!repetido) {
			int PosicaoEncontrada = -1;
			for (int i = 0; i < totalProdutos && PosicaoEncontrada == -1; i++) { // verificando produtos dentro do estoque
				if (strcmp(estoque[i].Nome, Itens[TotalItens].Nome) == 0) { // comparando nomes
					PosicaoEncontrada = i; // guardando posição encontrada
				}
			}

			if (PosicaoEncontrada != -1 && estoque[PosicaoEncontrada].Preco == 0) {
				estoque[PosicaoEncontrada] = PrecificarProduto(estoque[PosicaoEncontrada]); // verificando se produto está indo com o preço
			}

			Itens[TotalItens].PosicaoNoEstoque = PosicaoEncontrada;
			TotalItens++; // só incrementa se não for repetido
		}
	}

	fin.close();

	bool Falhou = false; // para verificar falhas

	for (int i = 0; i < TotalItens; i++) {
		if (Itens[i].PosicaoNoEstoque == -1) { // verificando se produto existe no estoque
			if (!Falhou) {
				cout << "Pedido falhou!\n";
			}
			Falhou = true;

			cout << Itens[i].Nome
				<< ": Produto não cadastrado no estoque!\n";
		}
		else {
			int Posicao = Itens[i].PosicaoNoEstoque;

			if (Itens[i].QuantidadeSolicitada > estoque[Posicao].Quant) { // verificando se tem produtos suficientes
				if (!Falhou) {
					cout << "Pedido falhou!\n";
				}
				Falhou = true;

				cout << Itens[i].Nome << ": Solicitado = " << Itens[i].QuantidadeSolicitada << " und. / Em estoque = " << estoque[Posicao].Quant << " und.\n";
			}
		}
	}

	if (Falhou) { // se deu problema, o programa para aqui
		return;
	}

	for (int i = 0; i < TotalItens; i++) { // se chegou aqui, atualizar o estoque
		int pos = Itens[i].PosicaoNoEstoque;
		if (pos < 0 || pos >= totalProdutos) { // se a posicao não existe mais no estoque após exclusões o pedido falha, porque não temos como acessar esse produto
			cout << "Pedido falhou!\n" << Itens[i].Nome << ": Produto não encontrado após atualização do estoque!\n";
			return;
		}
		estoque[pos].Quant -= Itens[i].QuantidadeSolicitada; // deduz a quantidade vendida do estoque
	}

	char NomeRecibo[120];
	CriarNomeRecibo(NomeArq, NomeRecibo); // formatando para ".nfc"
	ofstream fout(NomeRecibo); // abrindo/criando recibo

	if (!fout) {
		cout << "Erro ao criar arquivo de recibo!\n";
		return;
	}

	GeraRecibo(fout, Itens, TotalItens, estoque, totalProdutos); // gerando recibo com estoque atualizado
	fout.close();
}

void Adicionar(Produto** estoque, int& totalProdutos, int& capacidadeAtual, int& numExpansoes) {
	cout << "\nAdicionar\n" << "---------\n";

	char nomeDigitado[50];
	float precoDigitado;
	int quantDigitada;
	cout << "Produto: ";
	cin >> nomeDigitado;

	FormatarNomeProduto(nomeDigitado);
	int Posicao = ProcurarProdutoRepetido(*estoque, totalProdutos, nomeDigitado);

	cout << "Preço: ";
	cin >> precoDigitado;
	cout << "Quantidade: ";
	cin >> quantDigitada;

	if (Posicao != -1) { // se produto já existir
		(*estoque)[Posicao].Preco = precoDigitado;
		(*estoque)[Posicao].Quant += quantDigitada;

		cout << "\nQuantidade atualizada.\n";
		return;
	}

	if (totalProdutos >= capacidadeAtual) { // expansão dinâmica se necessário
		capacidadeAtual += 2 * (++numExpansoes);
		Produto* temp = new Produto[capacidadeAtual];
		for (int i = 0; i < totalProdutos; i++) temp[i] = (*estoque)[i];
		delete[] * estoque;
		*estoque = temp;
	}

	strcpy((*estoque)[totalProdutos].Nome, nomeDigitado); // adicionar novo produto
	(*estoque)[totalProdutos].Preco = precoDigitado;
	(*estoque)[totalProdutos].Quant = quantDigitada;
	totalProdutos++;

	cout << "Novo produto adicionado!\n";
}

void Excluir(Produto** estoque, int& totalProdutos) {
	cout << "\nExcluir\n" << "-------\n";

	if (totalProdutos == 0) {
		cout << "Nenhum produto no estoque.";
		return;
	}

	for (int i = 0; i < totalProdutos; i++) {
		cout << (i + 1) << ") " << (*estoque)[i].Nome << endl;
	}

	int NumProduto;
	cout << "Número do Produto: ";
	cin >> NumProduto;

	if (NumProduto < 1 || NumProduto > totalProdutos) {
		cout << "Opção inválida.\n";
		return;
	}

	int Indice = NumProduto - 1;
	char Confirmacao;
	cout << "Deseja excluir \"" << (*estoque)[Indice].Nome << "\" (S/N)? ";
	cin >> Confirmacao;

	if (Confirmacao != 'S' && Confirmacao != 's') {
		cout << "Exclusão cancelada.\n";
		return;
	}

	for (int i = Indice; i < totalProdutos - 1; i++) {
		(*estoque)[i] = (*estoque)[i + 1]; // shift left
	}

	totalProdutos--;
	cout << "Produto excluido.\n";
}

void Listar(Produto estoque[], int totalProdutos) {
	cout << "\nListar\n" << "--------\n";

	if (totalProdutos == 0) {
		cout << "Nenhum produto no estoque.\n";
		return;
	}

	for (int i = 0; i < totalProdutos; i++) {
		cout << estoque[i].Nome << "\t- R$" << fixed << setprecision(2) << estoque[i].Preco << " - " << estoque[i].Quant << " und.\n";
	}
}