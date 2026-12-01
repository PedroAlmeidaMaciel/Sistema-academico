

#include "../src/Nota.h"
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

int totalTestes = 0;
int testesOk = 0;

void verificar(bool condicao, const std::string& descricao) {
    totalTestes++;
    if (condicao) {
        testesOk++;
        std::cout << "[OK]     " << descricao << std::endl;
    } else {
        std::cout << "[FALHOU] " << descricao << std::endl;
    }
}

bool iguais(double a, double b) {
    return std::fabs(a - b) < 0.001;
}

int main() {
    std::cout << "=== TESTES DA CLASSE NOTA ===" << std::endl;

    Nota aprovado("1", "X", 8.0, 7.0, 9.0);
    verificar(iguais(aprovado.calcularMedia(), 8.10), "Média de 8, 7 e 9 é 8,10");
    verificar(aprovado.calcularSituacao() == "Aprovado", "Média 8,10 resulta em Aprovado");

    Nota limiteAprovacao("2", "X", 7.0, 7.0, 7.0);
    verificar(iguais(limiteAprovacao.calcularMedia(), 7.00), "Média de 7, 7 e 7 é 7,00");
    verificar(limiteAprovacao.calcularSituacao() == "Aprovado", "Média 7,00 (limite) resulta em Aprovado");

    Nota recuperacao("3", "X", 6.0, 5.0, 7.0);
    verificar(iguais(recuperacao.calcularMedia(), 6.10), "Média de 6, 5 e 7 é 6,10");
    verificar(recuperacao.calcularSituacao() == "Recuperação", "Média 6,10 resulta em Recuperação");

    Nota limiteRecuperacao("4", "X", 5.0, 5.0, 5.0);
    verificar(limiteRecuperacao.calcularSituacao() == "Recuperação", "Média 5,00 (limite) resulta em Recuperação");

    Nota reprovado("5", "X", 5.0, 6.0, 4.0);
    verificar(iguais(reprovado.calcularMedia(), 4.90), "Média de 5, 6 e 4 é 4,90");
    verificar(reprovado.calcularSituacao() == "Reprovado", "Média 4,90 resulta em Reprovado");

    Nota notaMaxima("6", "X", 10.0, 10.0, 10.0);
    verificar(iguais(notaMaxima.calcularMedia(), 10.0), "Média de 10, 10 e 10 é 10,00");

    verificar(Nota::notaValida(0.0) && Nota::notaValida(10.0), "Notas 0 e 10 são válidas");
    verificar(!Nota::notaValida(-1.0), "Nota -1 é inválida");
    verificar(!Nota::notaValida(10.5), "Nota 10,5 é inválida");

    std::vector<Nota> turma;
    turma.push_back(reprovado);        
    turma.push_back(aprovado);         
    turma.push_back(limiteAprovacao);  
    turma.push_back(recuperacao);      
    Nota::ordenarPorMedia(turma);
    verificar(iguais(turma[0].calcularMedia(), 8.10) && iguais(turma[1].calcularMedia(), 7.00) &&
              iguais(turma[2].calcularMedia(), 6.10) && iguais(turma[3].calcularMedia(), 4.90),
              "Ranking ordenado: 8,10 > 7,00 > 6,10 > 4,90");
    verificar(iguais(Nota::mediaGeral(turma), 6.53), "Média geral da turma é 6,53");

    std::vector<Nota> vazia;
    verificar(iguais(Nota::mediaGeral(vazia), 0.0), "Média geral de lista vazia é 0");

    std::cout << "\nResultado: " << testesOk << " de " << totalTestes << " testes passaram." << std::endl;
    return (testesOk == totalTestes) ? 0 : 1;
}
