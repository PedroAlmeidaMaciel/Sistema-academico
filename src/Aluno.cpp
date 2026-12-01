#include "Aluno.h"
#include "Utils.h"
#include <iostream>

Aluno::Aluno() {}

Aluno::Aluno(const std::string& matricula, const std::string& nome,
             const std::string& email, const std::string& curso)
    : Pessoa(nome, email) {
    this->matricula = matricula;
    this->curso = curso;
}

std::string Aluno::getMatricula() const { return matricula; }
std::string Aluno::getCurso() const { return curso; }

void Aluno::exibir() const {
    std::cout << coluna(matricula, 12) << coluna(nome, 25)
              << coluna(email, 28) << curso << std::endl;
}
