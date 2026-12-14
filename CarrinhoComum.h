#ifndef CARRINHOCOMUM_H
#define CARRINHOCOMUM_H

#include "Carrinho.h"

// Carrinho com limite de unidades e sem desconto
class CarrinhoComum : public Carrinho {
private:
    int limiteItens;

public:
    CarrinhoComum(const std::string& codigo, const std::string& cliente, int limiteItens);

    bool adicionarItem(const std::string& nome, double preco, int qtd) override;
    void exibirCarrinho() const override;
};

#endif
