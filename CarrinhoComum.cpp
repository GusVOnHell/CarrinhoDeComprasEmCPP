#include "CarrinhoComum.h"

#include <iostream>

CarrinhoComum::CarrinhoComum(const std::string& codigo, const std::string& cliente,
                             int limiteItens)
    : Carrinho(codigo, cliente), limiteItens(limiteItens > 0 ? limiteItens : 1) {}

bool CarrinhoComum::adicionarItem(const std::string& nome, double preco, int qtd) {
    // Subtracao evita estouro de inteiro na comparacao
    if (qtd > limiteItens - quantidadeDeUnidades()) {
        registrar("Adicao recusada: " + std::to_string(qtd) + " x " + nome
                  + " ultrapassa o limite de " + std::to_string(limiteItens) + " itens");
        return false;
    }
    return inserirItem(nome, preco, qtd);
}

void CarrinhoComum::exibirCarrinho() const {
    registrar("Exibicao do carrinho");
    std::cout << "=== CARRINHO COMUM ===\n";
    listarItens();
    std::cout << "Itens: " << quantidadeDeUnidades() << " de " << limiteItens << "\n";
}
