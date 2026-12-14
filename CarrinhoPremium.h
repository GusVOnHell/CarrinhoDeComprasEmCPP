#ifndef CARRINHOPREMIUM_H
#define CARRINHOPREMIUM_H

#include "Carrinho.h"
#include "IDesconto.h"

// Carrinho sem limite de itens e com desconto
class CarrinhoPremium : public Carrinho, public IDesconto {
private:
    double taxaDesconto;  // fracao: 0.10 = 10%
    bool descontoAplicado;

protected:
    double fatorPagamento() const override;

public:
    CarrinhoPremium(const std::string& codigo, const std::string& cliente,
                    double taxaDesconto);

    void aplicarDesconto() override;
    bool adicionarItem(const std::string& nome, double preco, int qtd) override;
    void exibirCarrinho() const override;
};

#endif
