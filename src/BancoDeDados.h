#ifndef BANCODEDADOS_H
#define BANCODEDADOS_H

#include "Aluno.h"
#include "Disciplina.h"
#include "Nota.h"
#include <pqxx/pqxx>
#include <string>
#include <vector>


class BancoDeDados {
private:
    pqxx::connection conexao;

public:
    BancoDeDados(const std::string& dadosConexao);

    void inserirAluno(const Aluno& aluno);
    std::vector<Aluno> listarAlunos();
    bool buscarAluno(const std::string& matricula, Aluno& alunoEncontrado);
    bool removerAluno(const std::string& matricula);

    void inserirDisciplina(const Disciplina& disciplina);
    std::vector<Disciplina> listarDisciplinas();
    bool buscarDisciplina(const std::string& codigo, Disciplina& disciplinaEncontrada);

    bool salvarNotas(const Nota& nota);
    std::vector<Nota> notasDoAluno(const std::string& matricula);
    std::vector<Nota> notasDaDisciplina(const std::string& codigo);
};

#endif
