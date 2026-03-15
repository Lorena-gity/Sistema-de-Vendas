#include "Produto.h"

void MenuSalgados(Produto** estoque, int& totalProdutos, int& capacidadeAtual, int& nExpansoes);
void Pedir(Produto estoque[], int& totalProdutos);
void Adicionar(Produto** estoque, int& totalProdutos, int& capacidadeAtual, int& nExpansoes);
void Excluir(Produto** estoque, int& totalProdutos);
void Listar(Produto estoque[], int totalProdutos);