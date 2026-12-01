#ifndef ALUNO_H
#define ALUNO_H

#include "Pessoa.h"
#include <string>


class Aluno : public Pessoa {
private:
    std::string matricula;
    std::string curso;

public:
    Aluno();
    Aluno(const std::string& matricula, const std::string& nome,
          const std::string& email, const std::string& curso);

    std::string getMatricula() const;
    std::string getCurso() const;

    void exibir() const override;
};

#endif
