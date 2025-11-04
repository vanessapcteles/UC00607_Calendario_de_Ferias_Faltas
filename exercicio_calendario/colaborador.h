#ifndef COLABORADOR_H
#define COLABORADOR_H
#include "calendario.cpp"
#include <iostream>
#include "colaborador.cpp"
#include <string>
#include <vector>
#include <map>

enum TipoMarcacao {
    LIVRE,    // ' '
    FERIAS,   // 'F'
    FALTA,    // 'X'
    FIM_SEMANA // 'S' ou algum marcador visualmente diferente
};

using CalendarioAnual = std::map<int, TipoMarcacao>;

struct Colaborador {
    std::string nome;
    CalendarioAnual calendario;
};


void adicionarColaborador(std::vector<Colaborador>& lista);
bool verificarDuplicado(const std::vector<Colaborador>& lista, const std::string& nome);
void listarColaboradores(const std::vector<Colaborador>& lista);
int encontrarColaborador(const std::vector<Colaborador>& lista, const std::string& nome);

#endif