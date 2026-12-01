#ifndef PESSOA_H
#define PESSOA_H

#include <string>

class Pessoa {
protected:
    std::string nome;
    std::string email;

public:
    Pessoa();
    Pessoa(const std::string& nome, const std::string& email);
    virtual ~Pessoa() {}

    std::string getNome() const;
    std::string getEmail() const;
    void setNome(const std::string& nome);
    void setEmail(const std::string& email);

    bool emailValido() const;

    virtual void exibir() const;
};

#endif
