#ifndef ENTRADA_H
#define ENTRADA_H

#include <string>

// Lancada quando a entrada termina (Ctrl+D / Ctrl+Z), evitando loop infinito
struct FimDaEntrada {};

// Leituras validadas: repetem a pergunta ate receber um valor correto
std::string lerTexto(const std::string& mensagem);
int lerInteiro(const std::string& mensagem, int minimo, int maximo);
double lerDecimal(const std::string& mensagem, double minimo, double maximo);

#endif
