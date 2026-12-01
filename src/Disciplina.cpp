#include "Disciplina.h"
#include "Utils.h"
#include <iostream>

Disciplina::Disciplina() {
    cargaHoraria = 0;
}

Disciplina::Disciplina(const std::string& codigo, const std::string& nome, int cargaHoraria) {
    this->codigo = codigo;
    this->nome = nome;
    this->cargaHoraria = cargaHoraria;
}

std::string Disciplina::getCodigo() const { return codigo; }
std::string Disciplina::getNome() const { return nome; }
int Disciplina::getCargaHoraria() const { return cargaHoraria; }

void Disciplina::exibir() const {
    std::cout << coluna(codigo, 10) << coluna(nome, 35) << cargaHoraria << "h" << std::endl;
}
