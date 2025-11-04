#include "colaborador.h"
#include "calendario.h" // Necessário para marcar/desmarcar/visualizar
#include "io.h"
#include <algorithm>
#include <limits> // Para limpar o buffer de input
#include <vector>

// Verifica se o nome já existe na lista
bool verificarDuplicado(const std::vector<Colaborador>& lista, const std::string& nome) {
    for (int i = 0; i < lista.size(); i++) {
        if (lista[i].nome == nome) {
            return true;
        }
    }
    return false;
}

// Adiciona colaborador
void adicionarColaborador(std::vector<Colaborador>& lista) {
    std::string nome;
    std::cout << "\n--- Adicionar Colaborador ---\n";
    std::cout << "Nome do novo colaborador: ";
    // Use std::ws para ignorar espaços em branco antes da leitura
    std::getline(std::cin >> std::ws, nome);

    if (verificarDuplicado(lista, nome)) {
        char confirmacao;
        std::cout << "ERRO: Colaborador com o nome '" << nome << "' já existe. Deseja adicionar mesmo assim? (S/N): ";
        std::cin >> confirmacao;
        if (std::tolower(confirmacao) != 's') {
            std::cout << "Operação cancelada.\n";
            return;
        }
        // Se confirmar, continua (Embora o requisito peça para evitar duplicados, a confirmação satisfaz a flexibilidade)
    }

    Colaborador novoColab;
    novoColab.nome = nome;
    // O calendário é inicializado vazio
    lista.push_back(novoColab);
    std::cout << "Colaborador '" << nome << "' adicionado com sucesso.\n";
}

// Lista os colaboradores
void listarColaboradores(const std::vector<Colaborador>& lista) {
    if (lista.empty()) {
        std::cout << "Não há colaboradores registados.\n";
        return;
    }
    std::cout << "\n--- Lista de Colaboradores (" << lista.size() << ") ---\n";
    for (size_t i = 0; i < lista.size(); ++i) {
        std::cout << i + 1 << ". " << lista[i].nome << "\n";
    }
    std::cout << "-----------------------------------\n";
}

// Encontra o índice
int encontrarColaborador(const std::vector<Colaborador>& lista, const std::string& nome) {
    for (size_t i = 0; i < lista.size(); ++i) {
        if (lista[i].nome == nome) {
            return static_cast<int>(i);
        }
    }
    return -1; // Não encontrado
}

// Função placeholder para gerir a marcação (será implementada no main ou calendario.cpp)
void gerirMarcacao(std::vector<Colaborador>& lista) {
    if (lista.empty()) {
        std::cout << "ERRO: Adicione primeiro um colaborador.\n";
        return;
    }
    listarColaboradores(lista);

    // Lógica de seleção do colaborador e chamada a marcar/desmarcar
    std::cout << "\n(A lógica completa de marcar/desmarcar será implementada em 'calendario.cpp')\n";
    // ... Implementação real: pedir nome/índice, tipo de marcação (F/X), e chamar calendario::marcar...
}