#define _CRT_SECURE_NO_WARNINGS
#include "Produto.h"
#include <iostream>
#include <fstream>
#include <cctype>
#include <cstring>
#include <iomanip>
using namespace std;

void FormatarNomeProduto(char nome[]) {
	if (nome[0] != '\0') { // se houver string
		nome[0] = toupper(nome[0]); // converte primeiro caractere para maiúsculo
		for (int i = 1; nome[i] != '\0'; i++) { // percorrendo string a partir do segundo caractere
			nome[i] = tolower(nome[i]); // convertendo o resto da palavra para minúsculo
		}
	}

	int tam = strlen(nome); // colocando na variavel tam o tamanho da string
	if (tam > 0 && nome[tam - 1] == 's') { // se existir a palavra e o ultimo caractere da palavra for 's'
		nome[tam - 1] = '\0'; // remove 's'
	}
}

int ProcurarProdutoRepetido(Produto lista[], int tam, const char nome[]) {
	for (int i = 0; i < tam; i++) { // verificando produtos
		if (strcmp(lista[i].Nome, nome) == 0) { // comparando se o nome dos produtos são iguais
			return i; // se forem iguais, existem produtos repetidos, então ele retorna o indice para passar para o próximo.
		}
	}
	return -1; // se não encontrou, não existe nenhum produto repetido (usei '-1' por que é um indice inválido, não existe)
}

Produto PrecificarProduto(Produto p) {
	if (strcmp(p.Nome, "Esfirra") == 0) p.Preco = 2.50;
	else if (strcmp(p.Nome, "Coxinha") == 0) p.Preco = 3.00;
	else if (strcmp(p.Nome, "Empada") == 0) p.Preco = 1.50;
	else if (strcmp(p.Nome, "Kibe") == 0) p.Preco = 2.00;
	else if (strcmp(p.Nome, "Risole") == 0) p.Preco = 1.00;
	else p.Preco = 0.0; // se não existir na tabela, o preço é 0
	return p;
}

void CriarNomeRecibo(char NomeArq[], char NomeRecibo[]) {
	int IndiceFinal = 0;
	while (NomeArq[IndiceFinal] != '\0') {
		NomeRecibo[IndiceFinal] = NomeArq[IndiceFinal]; // copiando o nome do arquivo
		IndiceFinal++;
	}

	int IndicePonto = IndiceFinal - 1;
	while (IndicePonto >= 0 && NomeRecibo[IndicePonto] != '.') { // localizando ponto
		IndicePonto--;
	}

	if (IndicePonto >= 0) {
		NomeRecibo[IndicePonto] = '\0'; // remove extensão ".txt"
	}
	else {
		NomeRecibo[IndiceFinal] = '\0';
	}

	char ExtensaoRecibo[] = ".nfc";
	int IndiceExt = 0;

	while (ExtensaoRecibo[IndiceExt] != '\0') {
		int IndiceFimRecibo = strlen(NomeRecibo);
		NomeRecibo[IndiceFimRecibo] = ExtensaoRecibo[IndiceExt]; // adicionando caractere por caractere
		NomeRecibo[IndiceFimRecibo + 1] = '\0';
		IndiceExt++;
	}
}

void GeraRecibo(ofstream& fout, ItemPedido Itens[], int TotalItens, Produto estoque[], int totalProdutos) {
    fout << "Super Lanches";
    fout << "\n-----------------------------------------\n";

    float TotalCompra = 0; // acumulando valor total da compra

    for (int i = 0; i < TotalItens; i++) { // percorrendo produtos do estoque
        int pos = Itens[i].PosicaoNoEstoque;
		if (pos < 0 || pos >= totalProdutos) { // verificando validade do indice
			cout << "Erro: produto " << Itens[i].Nome << " não encontrado no estoque.\n";
		}
		else {
			float SubTotal = estoque[pos].Preco * Itens[i].QuantidadeSolicitada; // calculando subtotal do produto
			TotalCompra += SubTotal; // somando subtotal ao total geral

			fout << Itens[i].Nome << "\t\t" << Itens[i].QuantidadeSolicitada << "\t" << fixed << setprecision(2) << estoque[pos].Preco << "/und.\t=\tR$" << SubTotal << endl; // escrevendo produto no recibo
		}
    }
    fout << "-----------------------------------------\n";

    float Desconto = 0;
    if (TotalCompra >= 100.0) { // verificando se desconto deve ser aplicado
		Desconto = TotalCompra * 0.10; // aplicando desconto de 10% se compra passar dos 100 reais
	}
    float TotalFinal = TotalCompra - Desconto; // calculando total final apos desconto

    fout << "\t\t\tCompra\t\t=\tR$" << fixed << setprecision(2) << TotalCompra << endl;

    fout << "\t\t\tDesconto\t=\tR$" << fixed << setprecision(2) << Desconto << endl;

    fout << "\t\t\tTotal\t\t=\tR$" << fixed << setprecision(2) << TotalFinal << endl;
}

void ExpandirVetor(Produto** estoque, int totalProdutos, int& capacidadeAtual, int& nExpansoes) {
	if (totalProdutos < capacidadeAtual) {
		return;
	}

	nExpansoes++;
	int novaCapacidade = capacidadeAtual + 2 * nExpansoes;
	if (novaCapacidade <= 0) {
		novaCapacidade = 2;
	}

	Produto* novo = new Produto[novaCapacidade];
	for (int i = 0; i < totalProdutos; i++) {
		novo[i] = (*estoque)[i];
	}

	if (*estoque) {
		delete[] * estoque;
	}
	*estoque = novo;
	capacidadeAtual = novaCapacidade;
}

void CarregarBinario(Produto** estoque, int& total, int& capacidadeAtual, int& nExpansoes, const char* nomeArq) {
	ifstream fin(nomeArq, ios::binary);
	if (!fin) { // se não existir o arquivo, inicializa vetor vazio
		total = 0;
		*estoque = nullptr;
		capacidadeAtual = 0;
		nExpansoes = 0;
		return;
	}

	int totalTemp = 0;
	fin.read((char*)&totalTemp, sizeof(int)); // lendo total de produtos
	if (fin.fail() || totalTemp < 0) { // verificando integridade
		total = 0;
		*estoque = nullptr;
		capacidadeAtual = 0;
		nExpansoes = 0;
		fin.close();
		return;
	}

	Produto* novo = new Produto[totalTemp]; // criando vetor dinâmico com capacidade inicial
	fin.read((char*)novo, totalTemp * sizeof(Produto)); // lendo produtos do binário
	if (fin.fail()) { // checando leitura
		delete[] novo;
		total = 0;
		*estoque = nullptr;
		capacidadeAtual = 0;
		nExpansoes = 0;
		fin.close();
		return;
	}

	for (int i = 0; i < totalTemp; i++) { // padronizando nomes e precificação automática
		FormatarNomeProduto(novo[i].Nome);
		novo[i] = PrecificarProduto(novo[i]);
	}

	if (*estoque) delete[] * estoque; // liberando vetor antigo, se existir

	*estoque = novo; // estoque aponta para o vetor carregado
	total = totalTemp; // quantidade de produtos
	capacidadeAtual = totalTemp; // capacidade inicial igual ao total
	nExpansoes = 0; // ainda não houve expansões

	fin.close();
}

void SalvarBinario(Produto* estoque, int total, const char* nomeArq) {
	ofstream fout(nomeArq, ios::binary | ios::trunc);
	if (!fout) {
		cout << "Erro ao salvar arquivo binário!\n";
		return;
	}

	fout.write((char*)&total, sizeof(int));
	if (total > 0) fout.write((char*)estoque, total * sizeof(Produto));
	fout.close();
}