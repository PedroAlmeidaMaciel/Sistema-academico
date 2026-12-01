#include "BancoDeDados.h"


BancoDeDados::BancoDeDados(const std::string& dadosConexao)
    : conexao(dadosConexao) {}


void BancoDeDados::inserirAluno(const Aluno& aluno) {
    pqxx::work transacao(conexao);
    transacao.exec_params(
        "INSERT INTO alunos (matricula, nome, email, curso) VALUES ($1, $2, $3, $4)",
        aluno.getMatricula(), aluno.getNome(), aluno.getEmail(), aluno.getCurso());
    transacao.commit();
}

std::vector<Aluno> BancoDeDados::listarAlunos() {
    std::vector<Aluno> lista;
    pqxx::work transacao(conexao);
    pqxx::result resultado = transacao.exec(
        "SELECT matricula, nome, email, curso FROM alunos ORDER BY nome");
    for (const auto& linha : resultado) {
        Aluno aluno(linha[0].as<std::string>(), linha[1].as<std::string>(),
                    linha[2].as<std::string>(), linha[3].as<std::string>());
        lista.push_back(aluno);
    }
    return lista;
}

bool BancoDeDados::buscarAluno(const std::string& matricula, Aluno& alunoEncontrado) {
    pqxx::work transacao(conexao);
    pqxx::result resultado = transacao.exec_params(
        "SELECT matricula, nome, email, curso FROM alunos WHERE matricula = $1",
        matricula);
    if (resultado.empty()) {
        return false;
    }
    alunoEncontrado = Aluno(resultado[0][0].as<std::string>(), resultado[0][1].as<std::string>(),
                            resultado[0][2].as<std::string>(), resultado[0][3].as<std::string>());
    return true;
}

bool BancoDeDados::removerAluno(const std::string& matricula) {
    pqxx::work transacao(conexao);
    pqxx::result resultado = transacao.exec_params(
        "DELETE FROM alunos WHERE matricula = $1", matricula);
    transacao.commit();
    return resultado.affected_rows() > 0;
}

void BancoDeDados::inserirDisciplina(const Disciplina& disciplina) {
    pqxx::work transacao(conexao);
    transacao.exec_params(
        "INSERT INTO disciplinas (codigo, nome, carga_horaria) VALUES ($1, $2, $3)",
        disciplina.getCodigo(), disciplina.getNome(), disciplina.getCargaHoraria());
    transacao.commit();
}

std::vector<Disciplina> BancoDeDados::listarDisciplinas() {
    std::vector<Disciplina> lista;
    pqxx::work transacao(conexao);
    pqxx::result resultado = transacao.exec(
        "SELECT codigo, nome, carga_horaria FROM disciplinas ORDER BY codigo");
    for (const auto& linha : resultado) {
        Disciplina disciplina(linha[0].as<std::string>(), linha[1].as<std::string>(),
                              linha[2].as<int>());
        lista.push_back(disciplina);
    }
    return lista;
}

bool BancoDeDados::buscarDisciplina(const std::string& codigo, Disciplina& disciplinaEncontrada) {
    pqxx::work transacao(conexao);
    pqxx::result resultado = transacao.exec_params(
        "SELECT codigo, nome, carga_horaria FROM disciplinas WHERE codigo = $1", codigo);
    if (resultado.empty()) {
        return false;
    }
    disciplinaEncontrada = Disciplina(resultado[0][0].as<std::string>(),
                                      resultado[0][1].as<std::string>(),
                                      resultado[0][2].as<int>());
    return true;
}


bool BancoDeDados::salvarNotas(const Nota& nota) {
    pqxx::work transacao(conexao);

    pqxx::result existe = transacao.exec_params(
        "SELECT id FROM notas WHERE matricula_aluno = $1 AND codigo_disciplina = $2",
        nota.getMatriculaAluno(), nota.getCodigoDisciplina());

    bool inseriu;
    if (existe.empty()) {
        transacao.exec_params(
            "INSERT INTO notas (matricula_aluno, codigo_disciplina, nota1, nota2, nota3) "
            "VALUES ($1, $2, $3, $4, $5)",
            nota.getMatriculaAluno(), nota.getCodigoDisciplina(),
            nota.getNota(0), nota.getNota(1), nota.getNota(2));
        inseriu = true;
    } else {
        transacao.exec_params(
            "UPDATE notas SET nota1 = $1, nota2 = $2, nota3 = $3 "
            "WHERE matricula_aluno = $4 AND codigo_disciplina = $5",
            nota.getNota(0), nota.getNota(1), nota.getNota(2),
            nota.getMatriculaAluno(), nota.getCodigoDisciplina());
        inseriu = false;
    }
    transacao.commit();
    return inseriu;
}

std::vector<Nota> BancoDeDados::notasDoAluno(const std::string& matricula) {
    std::vector<Nota> lista;
    pqxx::work transacao(conexao);
    pqxx::result resultado = transacao.exec_params(
        "SELECT n.matricula_aluno, n.codigo_disciplina, n.nota1, n.nota2, n.nota3, d.nome "
        "FROM notas n "
        "JOIN disciplinas d ON d.codigo = n.codigo_disciplina "
        "WHERE n.matricula_aluno = $1 "
        "ORDER BY d.codigo", matricula);
    for (const auto& linha : resultado) {
        Nota nota(linha[0].as<std::string>(), linha[1].as<std::string>(),
                  linha[2].as<double>(), linha[3].as<double>(), linha[4].as<double>());
        nota.setNomeDisciplina(linha[5].as<std::string>());
        lista.push_back(nota);
    }
    return lista;
}

std::vector<Nota> BancoDeDados::notasDaDisciplina(const std::string& codigo) {
    std::vector<Nota> lista;
    pqxx::work transacao(conexao);
    pqxx::result resultado = transacao.exec_params(
        "SELECT n.matricula_aluno, n.codigo_disciplina, n.nota1, n.nota2, n.nota3, a.nome "
        "FROM notas n "
        "JOIN alunos a ON a.matricula = n.matricula_aluno "
        "WHERE n.codigo_disciplina = $1", codigo);
    for (const auto& linha : resultado) {
        Nota nota(linha[0].as<std::string>(), linha[1].as<std::string>(),
                  linha[2].as<double>(), linha[3].as<double>(), linha[4].as<double>());
        nota.setNomeAluno(linha[5].as<std::string>());
        lista.push_back(nota);
    }
    return lista;
}
