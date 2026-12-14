#ifndef CARRINHO_H
#define CARRINHO_H

#include <cstddef>
#include <string>
#include <vector>
#include "IOperacoesCarrinho.h"

// Formata um valor com duas casas decimais
std::string formatarValor(double valor);

// Classe abstrata: atributos e metodos comuns a todos os carrinhos.
// adicionarItem e exibirCarrinho continuam puramente virtuais (herdados da interface).
class Carrinho : public IOperacoesCarrinho {
private:
    std::string codigo;
    std::string cliente;
    double total;
    std::vector<std::string> itens;  // nomes (conforme o UML)
    std::vector<double> precos;      // mesmo indice de itens
    std::vector<int> quantidades;    // mesmo indice de itens
    // mutable: consultas const tambem precisam ser registradas
    mutable std::vector<std::string> historico;

    int buscarItem(const std::string& nome) const;

protected:
    void registrar(const std::string& operacao) const;
    bool inserirItem(const std::string& nome, double preco, int qtd);
    void recalcularTotal();
    // Cada subclasse define o quanto do subtotal sera cobrado
    virtual double fatorPagamento() const;
    double calcularSubtotal() const;
    int quantidadeDeUnidades() const;
    void listarItens() const;

public:
    Carrinho(const std::string& codigo, const std::string& cliente);

    bool removerItem(const std::string& nome) override;
    double consultarTotal() const override;

    const std::string& getCodigo() const;
    const std::string& getCliente() const;
    std::string ultimoRegistro() const;
    void exibirHistorico() const;
};

#endif
