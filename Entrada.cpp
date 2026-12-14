#include "Entrada.h"

#include <iostream>
#include <sstream>

// getline le a linha inteira, entao nomes com espaco funcionam
std::string lerTexto(const std::string& mensagem) {
    while (true) {
        std::cout << mensagem;
        std::string linha;
        if (!std::getline(std::cin, linha)) {
            throw FimDaEntrada();
        }
        std::size_t inicio = linha.find_first_not_of(" \t\r");
        if (inicio != std::string::npos) {
            std::size_t fim = linha.find_last_not_of(" \t\r");
            return linha.substr(inicio, fim - inicio + 1);
        }
        std::cout << "Campo obrigatorio.\n";
    }
}

int lerInteiro(const std::string& mensagem, int minimo, int maximo) {
    while (true) {
        std::istringstream texto(lerTexto(mensagem));
        int valor;
        char sobra;
        if (texto >> valor && !(texto >> sobra) && valor >= minimo && valor <= maximo) {
            return valor;
        }
        std::cout << "Digite um numero inteiro de " << minimo << " a " << maximo << ".\n";
    }
}

double lerDecimal(const std::string& mensagem, double minimo, double maximo) {
    while (true) {
        std::string linha = lerTexto(mensagem);
        for (std::size_t i = 0; i < linha.size(); i++) {
            if (linha[i] == ',') linha[i] = '.';  // aceita 10,50
        }
        std::istringstream texto(linha);
        double valor;
        char sobra;
        if (texto >> valor && !(texto >> sobra) && valor >= minimo && valor <= maximo) {
            return valor;
        }
        std::cout << "Valor invalido. Use um numero de " << minimo << " a " << maximo << ".\n";
    }
}
