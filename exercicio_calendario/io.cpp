#include "io.h"
#include "Calendario.cpp"
#include "colaborador.h"
#include <fstream>
#include <sstream>
#include <algorithm>

// --- Funções de Persistência ---

// Formato de gravação por linha: NOME_CIFRADO|DiaDoAno:Tipo,DiaDoAno:Tipo,...
void guardarDados(const std::vector<Colaborador>& lista, const std::string& nomeFicheiro) {
    std::ofstream ficheiro(nomeFicheiro);
    if (!ficheiro.is_open()) {
        std::cerr << "ERRO: Não foi possível abrir o ficheiro '" << nomeFicheiro << "' para escrita.\n";
        return;
    }

    for (const auto& colab : lista) {
        // 1. Grava o Nome Cifrado
        ficheiro << encriptar(colab.nome, CHAVE_CESAR) << "|";

        // 2. Grava o Calendário
        for (const auto& par : colab.calendario) {
            // par.first = diaDoAno (int); par.second = TipoMarcacao (enum)
            char tipo_char = (par.second == FERIAS) ? 'F' : 'X';
            ficheiro << par.first << ":" << tipo_char << ",";
        }
        // Remove a última vírgula e adiciona newline (se houver marcações)
        ficheiro << "\n";
    }
    ficheiro.close();
    std::cout << "Dados guardados em '" << nomeFicheiro << "' (" << lista.size() << " colaboradores).\n";
}

void carregarDados(std::vector<Colaborador>& lista, const std::string& nomeFicheiro) {
    std::ifstream ficheiro(nomeFicheiro);
    if (!ficheiro.is_open()) {
        std::cout << "AVISO: Ficheiro de dados '" << nomeFicheiro << "' não encontrado. Iniciando sistema vazio.\n";
        return;
    }

    std::string linha;
    while (std::getline(ficheiro, linha)) {
        if (linha.empty()) continue;

        Colaborador novoColab;
        std::stringstream ss(linha);
        std::string parte;

        // 1. Ler NOME Cifrado e dados do Calendário (separados por '|')
        if (std::getline(ss, parte, '|')) {
            novoColab.nome = desencriptar(parte, CHAVE_CESAR);
        } else {
            // Se não houver '|', assume que a linha é apenas o nome cifrado (sem calendário)
            novoColab.nome = desencriptar(linha, CHAVE_CESAR);
            lista.push_back(novoColab);
            continue;
        }

        // 2. Ler e processar o Calendário (string de marcações)
        std::string calendario_str;
        if (std::getline(ss, calendario_str)) {
            std::stringstream ss_cal(calendario_str);
            std::string marcacao;
            while (std::getline(ss_cal, marcacao, ',')) {
                if (marcacao.empty()) continue;

                size_t pos_dois_pontos = marcacao.find(':');
                if (pos_dois_pontos != std::string::npos) {
                    try {
                        int diaDoAno = std::stoi(marcacao.substr(0, pos_dois_pontos));
                        char tipo_char = marcacao[pos_dois_pontos + 1];

                        TipoMarcacao tipo = LIVRE;
                        if (tipo_char == 'F') tipo = FERIAS;
                        else if (tipo_char == 'X') tipo = FALTA;

                        if (tipo != LIVRE) {
                            novoColab.calendario[diaDoAno] = tipo;
                        }
                    } catch (const std::exception& e) {
                        std::cerr << "ERRO de parsing em linha: " << linha << std::endl;
                    }
                }
            }
        }
        lista.push_back(novoColab);
    }
    ficheiro.close();
    std::cout << "Dados de '" << nomeFicheiro << "' carregados com sucesso (" << lista.size() << " colaboradores).\n";
}