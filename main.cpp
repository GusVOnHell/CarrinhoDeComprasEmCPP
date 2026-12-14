#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

#include "CarrinhoComum.h"
#include "CarrinhoPremium.h"
#include "Entrada.h"

// Operacoes que nao pertencem a um carrinho especifico (ou foram barradas no menu)
typedef std::vector<std::string> Log;

Carrinho* buscarCarrinho(const std::vector<Carrinho*>& carrinhos, const std::string& codigo) {
    for (std::size_t i = 0; i < carrinhos.size(); i++) {
        if (carrinhos[i]->getCodigo() == codigo) {
            return carrinhos[i];
        }
    }
    return nullptr;
}

// Pede o codigo, busca e avisa se nao existir
Carrinho* pedirCarrinho(const std::vector<Carrinho*>& carrinhos, Log& log) {
    std::string codigo = lerTexto("Codigo do carrinho: ");
    Carrinho* carrinho = buscarCarrinho(carrinhos, codigo);
    if (carrinho == nullptr) {
        std::cout << "Carrinho nao encontrado.\n";
        log.push_back("Tentativa em carrinho inexistente: " + codigo);
    }
    return carrinho;
}

void cadastrar(std::vector<Carrinho*>& carrinhos, Log& log) {
    int tipo = lerInteiro("Tipo (1-Comum, 2-Premium): ", 1, 2);
    std::string codigo = lerTexto("Codigo: ");
    if (buscarCarrinho(carrinhos, codigo) != nullptr) {
        std::cout << "Ja existe um carrinho com esse codigo.\n";
        log.push_back("Cadastro recusado: codigo repetido " + codigo);
        return;
    }
    std::string cliente = lerTexto("Cliente: ");

    if (tipo == 1) {
        int limite = lerInteiro("Limite de itens: ", 1, 1000);
        carrinhos.push_back(new CarrinhoComum(codigo, cliente, limite));
    } else {
        double taxa = lerDecimal("Desconto em % (ex: 10): ", 0.01, 99);
        carrinhos.push_back(new CarrinhoPremium(codigo, cliente, taxa / 100));
    }
    std::cout << "Carrinho cadastrado.\n";
    log.push_back("Carrinho " + codigo + " cadastrado");
}

void adicionar(Carrinho& carrinho) {
    std::string nome = lerTexto("Produto: ");
    double preco = lerDecimal("Preco unitario: ", 0.01, 1000000);
    int qtd = lerInteiro("Quantidade: ", 1, 1000);
    carrinho.adicionarItem(nome, preco, qtd);  // polimorfismo
    std::cout << carrinho.ultimoRegistro() << "\n";
}

void remover(Carrinho& carrinho) {
    carrinho.removerItem(lerTexto("Produto a remover: "));
    std::cout << carrinho.ultimoRegistro() << "\n";
}

void descontar(Carrinho& carrinho, Log& log) {
    // So quem realiza IDesconto pode receber desconto
    IDesconto* comDesconto = dynamic_cast<IDesconto*>(&carrinho);
    if (comDesconto == nullptr) {
        std::cout << "Desconto disponivel apenas no Carrinho Premium.\n";
        log.push_back("Desconto recusado: carrinho " + carrinho.getCodigo() + " e comum");
        return;
    }
    comDesconto->aplicarDesconto();
    std::cout << carrinho.ultimoRegistro() << "\n";
}

void exibirLog(Log& log) {
    log.push_back("Consulta do historico do sistema");
    std::cout << "--- Historico do sistema ---\n";
    for (std::size_t i = 0; i < log.size(); i++) {
        std::cout << i + 1 << ". " << log[i] << "\n";
    }
}

void exibirMenu() {
    std::cout << "\n===== LOJA VIRTUAL =====\n"
              << "1. Cadastrar carrinho\n"
              << "2. Adicionar item\n"
              << "3. Remover item\n"
              << "4. Consultar total\n"
              << "5. Exibir carrinho\n"
              << "6. Aplicar desconto (Premium)\n"
              << "7. Historico do carrinho\n"
              << "8. Historico do sistema\n"
              << "0. Sair\n";
}

int main() {
    std::vector<Carrinho*> carrinhos;
    Log log;

    try {
        int opcao;
        do {
            exibirMenu();
            opcao = lerInteiro("Opcao: ", 0, 8);

            if (opcao == 1) {
                cadastrar(carrinhos, log);
            } else if (opcao == 8) {
                exibirLog(log);
            } else if (opcao != 0) {
                // Opcoes 2 a 7 precisam de um carrinho
                Carrinho* carrinho = pedirCarrinho(carrinhos, log);
                if (carrinho == nullptr) continue;

                switch (opcao) {
                    case 2: adicionar(*carrinho); break;
                    case 3: remover(*carrinho); break;
                    case 4:
                        std::cout << "Total: R$ "
                                  << formatarValor(carrinho->consultarTotal()) << "\n";
                        break;
                    case 5: carrinho->exibirCarrinho(); break;
                    case 6: descontar(*carrinho, log); break;
                    case 7: carrinho->exibirHistorico(); break;
                }
            }
        } while (opcao != 0);
    } catch (const FimDaEntrada&) {
        std::cout << "\nEntrada encerrada.\n";
    }

    // Destrutor virtual na interface garante a destruicao correta
    for (std::size_t i = 0; i < carrinhos.size(); i++) {
        delete carrinhos[i];
    }
    return 0;
}
