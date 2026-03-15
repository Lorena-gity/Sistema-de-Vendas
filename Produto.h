#ifndef PRODUTO_H
#define PRODUTO_H

#include <fstream>
using namespace std;

struct Produto {
    char Nome[50];
    int Quant;
    float Preco;
};

struct ItemPedido {
    char Nome[50];
    int QuantidadeSolicitada;
    int PosicaoNoEstoque;
    float Preco;
};

void FormatarNomeProduto(char nome[]);
int ProcurarProdutoRepetido(Produto lista[], int tam, const char nome[]);
Produto PrecificarProduto(Produto p);
void CriarNomeRecibo(char NomeArq[], char NomeRecibo[]);
void GeraRecibo(ofstream& fout, ItemPedido Itens[], int TotalItens, Produto estoque[], int totalProdutos);
void ExpandirVetor(Produto** estoque, int totalProdutos, int& capacidadeAtual, int& nExpansoes);
void CarregarBinario(Produto** estoque, int& total, int& capacidadeAtual, int& nExpansoes, const char* nomeArq);
void SalvarBinario(Produto* estoque, int total, const char* nomeArq);

#endif