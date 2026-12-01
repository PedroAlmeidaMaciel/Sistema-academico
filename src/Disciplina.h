#ifndef DISCIPLINA_H
#define DISCIPLINA_H

#include <string>

class Disciplina {
private:
    std::string codigo;
    std::string nome;
    int cargaHoraria;

public:
    Disciplina();
    Disciplina(const std::string& codigo, const std::string& nome, int cargaHoraria);

    std::string getCodigo() const;
    std::string getNome() const;
    int getCargaHoraria() const;

    void exibir() const;
};

#endif
