#include "Nota.h"
#include <cmath>

const int PESOS[3] = {3, 3, 4};

const double MEDIA_APROVACAO = 7.0;
const double MEDIA_RECUPERACAO = 5.0;

Nota::Nota() {
    for (int i = 0; i < QUANTIDADE_NOTAS; i++) {
        notas[i] = 0.0;
    }
}

Nota::Nota(const std::string& matriculaAluno, const std::string& codigoDisciplina,
           double nota1, double nota2, double nota3) {
    this->matriculaAluno = matriculaAluno;
    this->codigoDisciplina = codigoDisciplina;
    notas[0] = nota1;
    notas[1] = nota2;
    notas[2] = nota3;
}

std::string Nota::getMatriculaAluno() const { return matriculaAluno; }
std::string Nota::getCodigoDisciplina() const { return codigoDisciplina; }
std::string Nota::getNomeAluno() const { return nomeAluno; }
std::string Nota::getNomeDisciplina() const { return nomeDisciplina; }
double Nota::getNota(int posicao) const { return notas[posicao]; }
void Nota::setNomeAluno(const std::string& nome) { nomeAluno = nome; }
void Nota::setNomeDisciplina(const std::string& nome) { nomeDisciplina = nome; }

double Nota::calcularMedia() const {
    double soma = 0.0;
    int somaPesos = 0;
    for (int i = 0; i < QUANTIDADE_NOTAS; i++) {
        soma = soma + notas[i] * PESOS[i];
        somaPesos = somaPesos + PESOS[i];
    }
    double media = soma / somaPesos;
    return std::round(media * 100) / 100;
}

std::string Nota::calcularSituacao() const {
    double media = calcularMedia();
    if (media >= MEDIA_APROVACAO) {
        return "Aprovado";
    } else if (media >= MEDIA_RECUPERACAO) {
        return "Recuperação";
    } else {
        return "Reprovado";
    }
}

bool Nota::notaValida(double valor) {
    return valor >= 0.0 && valor <= 10.0;
}

void Nota::ordenarPorMedia(std::vector<Nota>& lista) {
    int n = lista.size();
    for (int i = 0; i < n - 1; i++) {
        bool houveTroca = false;
        for (int j = 0; j < n - 1 - i; j++) {
            if (lista[j].calcularMedia() < lista[j + 1].calcularMedia()) {
                Nota temporaria = lista[j];
                lista[j] = lista[j + 1];
                lista[j + 1] = temporaria;
                houveTroca = true;
            }
        }
        if (!houveTroca) {
            break;   
        }
    }
}

double Nota::mediaGeral(const std::vector<Nota>& lista) {
    if (lista.empty()) {
        return 0.0;
    }
    double soma = 0.0;
    for (const Nota& n : lista) {
        soma = soma + n.calcularMedia();
    }
    return std::round(soma / lista.size() * 100) / 100;
}
