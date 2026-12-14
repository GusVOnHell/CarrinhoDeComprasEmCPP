#include "Carrinho.h"

#include <iomanip>
#include <iostream>
#include <sstream>

std::string formatarValor(double valor) {
    std::ostringstream saida;
    saida << std::fixed << std::setprecision(2) << valor;
    return saida.str();
}

Carrinho::Carrinho(const std::string& codigo, const std::string& cliente)
    : codigo(codigo), cliente(cliente), total(0.0) {
    registrar("Carrinho " + codigo + " criado para " + cliente);
}

void Carrinho::registrar(const std::string& operacao) const {
    historico.push_back(operacao);
}

// Retorna o indice do item ou -1 se nao existir
int Carrinho::buscarItem(const std::string& nome) const {
    for (std::size_t i = 0; i < itens.size(); i++) {
        if (itens[i] == nome) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool Carrinho::inserirItem(const std::string& nome, double preco, int qtd) {
    if (nome.empty() || preco <= 0 || qtd <= 0) {
        registrar("Adicao recusada: dados invalidos");
        return false;
    }

    int i = buscarItem(nome);
    if (i >= 0) {
        if (precos[i] != preco) {
            registrar("Adicao recusada: " + nome + " ja existe com preco R$ "
                      + formatarValor(precos[i]));
            return false;
        }
        quantidades[i] += qtd;
    } else {
        itens.push_back(nome);
        precos.push_back(preco);
        quantidades.push_back(qtd);
    }

    recalcularTotal();
    registrar("Adicionado: " + std::to_string(qtd) + " x " + nome
              + " (R$ " + formatarValor(preco) + " cada)");
    return true;
}

bool Carrinho::removerItem(const std::string& nome) {
    int i = buscarItem(nome);
    if (i < 0) {
        registrar("Remocao recusada: item " + nome + " nao encontrado");
        return false;
    }
    itens.erase(itens.begin() + i);
    precos.erase(precos.begin() + i);
    quantidades.erase(quantidades.begin() + i);
    recalcularTotal();
    registrar("Removido: " + nome);
    return true;
}

double Carrinho::calcularSubtotal() const {
    double soma = 0.0;
    for (std::size_t i = 0; i < itens.size(); i++) {
        soma += precos[i] * quantidades[i];
    }
    return soma;
}

double Carrinho::fatorPagamento() const {
    return 1.0;
}

void Carrinho::recalcularTotal() {
    total = calcularSubtotal() * fatorPagamento();
}

int Carrinho::quantidadeDeUnidades() const {
    int soma = 0;
    for (std::size_t i = 0; i < quantidades.size(); i++) {
        soma += quantidades[i];
    }
    return soma;
}

double Carrinho::consultarTotal() const {
    registrar("Consulta do total: R$ " + formatarValor(total));
    return total;
}

void Carrinho::listarItens() const {
    std::cout << "Codigo: " << codigo << " | Cliente: " << cliente << "\n";
    if (itens.empty()) {
        std::cout << "  (carrinho vazio)\n";
    }
    for (std::size_t i = 0; i < itens.size(); i++) {
        std::cout << "  " << itens[i] << " | " << quantidades[i] << " x R$ "
                  << formatarValor(precos[i]) << " = R$ "
                  << formatarValor(precos[i] * quantidades[i]) << "\n";
    }
    std::cout << "Total: R$ " << formatarValor(total) << "\n";
}

const std::string& Carrinho::getCodigo() const {
    return codigo;
}

const std::string& Carrinho::getCliente() const {
    return cliente;
}

std::string Carrinho::ultimoRegistro() const {
    return historico.empty() ? "" : historico.back();
}

void Carrinho::exibirHistorico() const {
    registrar("Consulta do historico");
    std::cout << "--- Historico do carrinho " << codigo << " ---\n";
    for (std::size_t i = 0; i < historico.size(); i++) {
        std::cout << i + 1 << ". " << historico[i] << "\n";
    }
}
