#ifndef SISTEMA_H
#define SISTEMA_H

#include "BancoDeDados.h"
#include <string>

class Sistema {
private:
    BancoDeDados& banco;

    std::string lerTexto(const std::string& mensagem);
    int lerInteiro(const std::string& mensagem, int minimo, int maximo);
    double lerNota(const std::string& mensagem);

    void mostrarMenu();

    void cadastrarAluno();
    void listarAlunos();
    void buscarAluno();
    void removerAluno();
    void cadastrarDisciplina();
    void listarDisciplinas();
    void lancarNotas();
    void boletimAluno();
    void relatorioDisciplina();

public:
    Sistema(BancoDeDados& banco);
    void executar();
};

#endif
