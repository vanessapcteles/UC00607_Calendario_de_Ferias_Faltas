#ifndef IO_H
#define IO_H

#include "Calendario.cpp"
#include <string>
#include <vector>

const int CHAVE_CESAR = 3; // Chave de encriptação pedagógica

// --- Funções de Cifra Fornecidas ---

std::string encriptar(const std::string &texto, int chave);
std::string desencriptar(const std::string &texto, int chave);

// --- Funções de Persistência ---

// Guarda os dados dos colaboradores no ficheiro
void guardarDados(const std::vector<Colaborador>& lista, const std::string& nomeFicheiro);

// Carrega os dados do ficheiro para o sistema
void carregarDados(std::vector<Colaborador>& lista, const std::string& nomeFicheiro);

#endif // IO_H