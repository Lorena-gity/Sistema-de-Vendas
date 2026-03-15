#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include "Menu.h"
#include "Produto.h"
using namespace std;

int main() {
    Produto* estoque = nullptr; // vetor dinâmico de produtos
    int totalProdutos = 0; // quantidade atual de produtos
    int capacidadeAtual = 0; // capacidade do vetor dinâmico
    int numExpansoes = 0; // número de expansões realizadas
    const char* arquivoBin = "Estoque.bin"; // arquivo binário do estoque

    CarregarBinario(&estoque, totalProdutos, capacidadeAtual, numExpansoes, arquivoBin); // carrega o estoque do binário, se existir

    if (totalProdutos == 0) { // se o estoque do binário estiver vazio, carrega do arquivo .txt
        ifstream fin("SuperLanches.txt"); // ler estoque inicial do ".txt"
        if (fin) {
            Produto p;
            totalProdutos = 0;
            capacidadeAtual = 4;
            estoque = new Produto[capacidadeAtual];
            numExpansoes = 0;

            char lixo[200];
            fin.getline(lixo, 200); // ignora titulo
            fin.getline(lixo, 200); // ignora traços

            while (fin >> p.Nome >> p.Quant) {
                FormatarNomeProduto(p.Nome); // padroniza nome
                p = PrecificarProduto(p); // aplica preço

                int pos = ProcurarProdutoRepetido(estoque, totalProdutos, p.Nome); // procura se já existe um produto igual no estoque
                if (pos != -1) { // se já existir, soma a quantidade
                    estoque[pos].Quant += p.Quant;
                }
                else { // se não existir, adiciona novo produto
                    if (totalProdutos >= capacidadeAtual) { // expansão dinâmica
                        capacidadeAtual += 2 * (++numExpansoes);
                        Produto* temp = new Produto[capacidadeAtual];
                        for (int i = 0; i < totalProdutos; i++) temp[i] = estoque[i];
                        delete[] estoque;
                        estoque = temp;
                    }

                    estoque[totalProdutos++] = p; // adiciona produto novo
                }
            }

            fin.close(); // fecha o arquivo .txt após leitura
        }
    }

    MenuSalgados(&estoque, totalProdutos, capacidadeAtual, numExpansoes);
    SalvarBinario(estoque, totalProdutos, arquivoBin);

    if (estoque) { // libera memória
        delete[] estoque;
    }
    return 0;
}