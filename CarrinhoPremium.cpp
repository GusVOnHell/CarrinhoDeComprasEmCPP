#include "CarrinhoPremium.h"

#include <iostream>

CarrinhoPremium::CarrinhoPremium(const std::string& codigo, const std::string& cliente,
                                 double taxaDesconto)
    : Carrinho(codigo, cliente),
      taxaDesconto(taxaDesconto > 0 && taxaDesconto < 1 ? taxaDesconto : 0.0),
      descontoAplicado(false) {}

double CarrinhoPremium::fatorPagamento() const {
    return descontoAplicado ? 1.0 - taxaDesconto : 1.0;
}

void CarrinhoPremium::aplicarDesconto() {
    if (descontoAplicado) {
        registrar("Desconto recusado: ja foi aplicado");
        return;
    }
    if (calcularSubtotal() <= 0) {
        registrar("Desconto recusado: carrinho vazio");
        return;
    }
    descontoAplicado = true;
    recalcularTotal();
    registrar("Desconto de " + formatarValor(taxaDesconto * 100) + "% aplicado");
}

bool CarrinhoPremium::adicionarItem(const std::string& nome, double preco, int qtd) {
    return inserirItem(nome, preco, qtd);
}

void CarrinhoPremium::exibirCarrinho() const {
    registrar("Exibicao do carrinho");
    std::cout << "=== CARRINHO PREMIUM ===\n";
    listarItens();
    std::cout << "Desconto de " << formatarValor(taxaDesconto * 100) << "%: "
              << (descontoAplicado ? "aplicado" : "nao aplicado") << "\n";
}
