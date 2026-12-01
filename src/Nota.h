#ifndef NOTA_H
#define NOTA_H

#include <string>
#include <vector>

class Nota {
private:
    std::string matriculaAluno;
    std::string codigoDisciplina;
    std::string nomeAluno;        
    std::string nomeDisciplina;   
    double notas[3];

public:
    static const int QUANTIDADE_NOTAS = 3;

    Nota();
    Nota(const std::string& matriculaAluno, const std::string& codigoDisciplina,
         double nota1, double nota2, double nota3);

    std::string getMatriculaAluno() const;
    std::string getCodigoDisciplina() const;
    std::string getNomeAluno() const;
    std::string getNomeDisciplina() const;
    double getNota(int posicao) const;
    void setNomeAluno(const std::string& nome);
    void setNomeDisciplina(const std::string& nome);

    double calcularMedia() const;

    std::string calcularSituacao() const;

    static bool notaValida(double valor);

    static void ordenarPorMedia(std::vector<Nota>& lista);

    static double mediaGeral(const std::vector<Nota>& lista);
};

#endif
