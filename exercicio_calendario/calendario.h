#ifndef CALENDARIO_H
#define CALENDARIO_H

#include <string>

struct Colaborador;

int diaSemana(int dia, int mes, int ano);
int diasNoMes(int mes, int ano);

std::string nomeMes(int mes);

// --- Funções de Validação e Conversão ---

// Verifica se a data é válida (ex: 30 de Fev, 31 em Abril)
bool dataValida(int dia, int mes, int ano);

// Converte a data (dia, mês, ano) no dia do ano (1 a 366)
int dataParaDiaDoAno(int dia, int mes, int ano);

// --- Funções de Marcação e Visualização ---

// Marcar/Desmarcar (principal ponto de validação de Fim de Semana)
inline void marcarDia(Colaborador &colab, int dia, int mes, int ano, TipoMarcacao tipo) {
}

void desmarcarDia(Colaborador& colab, int dia, int mes, int ano);

// Visualiza o calendário mensal do colaborador
void visualizarCalendario(const Colaborador& colab, int mes, int ano);

#endif // CALENDARIO_H