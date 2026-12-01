#include "Pessoa.h"
#include <iostream>

Pessoa::Pessoa() {}

Pessoa::Pessoa(const std::string& nome, const std::string& email) {
    this->nome = nome;
    this->email = email;
}

std::string Pessoa::getNome() const { return nome; }
std::string Pessoa::getEmail() const { return email; }
void Pessoa::setNome(const std::string& nome) { this->nome = nome; }
void Pessoa::setEmail(const std::string& email) { this->email = email; }

bool Pessoa::emailValido() const {
    size_t posicaoArroba = email.find('@');
    if (posicaoArroba == std::string::npos || posicaoArroba == 0) {
        return false;   
    }
    size_t posicaoPonto = email.find('.', posicaoArroba);
    if (posicaoPonto == std::string::npos || posicaoPonto == email.size() - 1) {
        return false;   
    }
    return true;
}

void Pessoa::exibir() const {
    std::cout << "Nome: " << nome << " | E-mail: " << email << std::endl;
}
