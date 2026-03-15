# Sistema de Vendas e Controle de Estoque
### Descrição

Este projeto consiste na implementação de um sistema simples de vendas e controle de estoque para uma empresa de salgadinhos. O sistema simula o funcionamento de uma distribuidora que recebe pedidos de lanchonetes através de arquivos texto, processa esses pedidos e gera automaticamente um recibo de compra, além de atualizar as quantidades de produtos disponíveis no estoque.

O programa possui um menu interativo no terminal, permitindo ao usuário gerenciar os produtos disponíveis, processar pedidos e consultar o estoque atual.

O estoque é armazenado em um arquivo binário, que é carregado na inicialização do programa para um vetor dinâmico em memória. Todas as operações (adição, exclusão, listagem e pedidos) são feitas sobre esse vetor durante a execução do sistema. O arquivo binário é atualizado apenas ao final do programa.

O projeto serve como prática de:

- Alocação dinâmica de memória;
- Manipulação manual de strings;
- Uso de arquivos texto e arquivos binários;
- Estruturas e vetores dinâmicos;
- Gerenciamento simples de estoque e processamento de pedidos.
