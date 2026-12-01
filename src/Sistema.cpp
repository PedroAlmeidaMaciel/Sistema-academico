#include "Sistema.h"
#include "Utils.h"
#include <cctype>
#include <cstdlib>
#include <iostream>

Sistema::Sistema(BancoDeDados& banco) : banco(banco) {}


std::string Sistema::lerTexto(const std::string& mensagem) {
    std::string texto;
    while (true) {
        std::cout << mensagem;
        if (!std::getline(std::cin, texto)) {
            std::cout << "\nEntrada encerrada. Saindo do sistema." << std::endl;
            std::exit(0);
        }

        size_t inicio = texto.find_first_not_of(" \t\r");
        if (inicio == std::string::npos) {
            std::cout << "  Este campo não pode ficar vazio." << std::endl;
            continue;
        }
        size_t fim = texto.find_last_not_of(" \t\r");
        return texto.substr(inicio, fim - inicio + 1);
    }
}


int Sistema::lerInteiro(const std::string& mensagem, int minimo, int maximo) {
    while (true) {
        std::string texto = lerTexto(mensagem);
        try {
            size_t posicao;
            int valor = std::stoi(texto, &posicao);
            if (posicao == texto.size() && valor >= minimo && valor <= maximo) {
                return valor;
            }
        } catch (const std::exception&) {
            
        }
        std::cout << "  Valor inválido. Digite um número inteiro entre "
                  << minimo << " e " << maximo << "." << std::endl;
    }
}

double Sistema::lerNota(const std::string& mensagem) {
    while (true) {
        std::string texto = lerTexto(mensagem);
        for (char& c : texto) {
            if (c == ',') {
                c = '.';
            }
        }
        try {
            size_t posicao;
            double valor = std::stod(texto, &posicao);
            if (posicao == texto.size() && Nota::notaValida(valor)) {
                return valor;
            }
        } catch (const std::exception&) {
            
        }
        std::cout << "  Nota inválida. Digite um valor entre 0 e 10." << std::endl;
    }
}


void Sistema::mostrarMenu() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "      SISTEMA DE CONTROLE ACADÊMICO" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << " 1 - Cadastrar aluno" << std::endl;
    std::cout << " 2 - Listar alunos" << std::endl;
    std::cout << " 3 - Buscar aluno por matrícula" << std::endl;
    std::cout << " 4 - Remover aluno" << std::endl;
    std::cout << " 5 - Cadastrar disciplina" << std::endl;
    std::cout << " 6 - Listar disciplinas" << std::endl;
    std::cout << " 7 - Lançar notas" << std::endl;
    std::cout << " 8 - Boletim do aluno" << std::endl;
    std::cout << " 9 - Relatório da disciplina" << std::endl;
    std::cout << " 0 - Sair" << std::endl;
    std::cout << "========================================" << std::endl;
}

void Sistema::executar() {
    int opcao;
    do {
        mostrarMenu();
        opcao = lerInteiro("Escolha uma opção: ", 0, 9);
        try {
            switch (opcao) {
                case 1: cadastrarAluno(); break;
                case 2: listarAlunos(); break;
                case 3: buscarAluno(); break;
                case 4: removerAluno(); break;
                case 5: cadastrarDisciplina(); break;
                case 6: listarDisciplinas(); break;
                case 7: lancarNotas(); break;
                case 8: boletimAluno(); break;
                case 9: relatorioDisciplina(); break;
                case 0: std::cout << "\nEncerrando o sistema. Até logo!" << std::endl; break;
            }
        } catch (const pqxx::unique_violation&) {
            std::cout << "\n[ERRO] Já existe um registro com esses dados "
                         "(matrícula, e-mail ou código repetido)." << std::endl;
        } catch (const pqxx::foreign_key_violation&) {
            std::cout << "\n[ERRO] Operação não permitida: registro vinculado a outro." << std::endl;
        } catch (const pqxx::check_violation&) {
            std::cout << "\n[ERRO] Valor fora do intervalo permitido." << std::endl;
        } catch (const pqxx::broken_connection&) {
            std::cout << "\n[ERRO] A conexão com o banco de dados foi perdida." << std::endl;
            opcao = 0;
        } catch (const std::exception& e) {
            std::cout << "\n[ERRO] Ocorreu um problema: " << e.what() << std::endl;
        }
    } while (opcao != 0);
}


void Sistema::cadastrarAluno() {
    std::cout << "\n--- CADASTRAR ALUNO ---" << std::endl;
    std::string matricula = lerTexto("Matrícula: ");

    Aluno existente;
    if (banco.buscarAluno(matricula, existente)) {
        std::cout << "\n[ERRO] Já existe um aluno com a matrícula " << matricula << "." << std::endl;
        return;
    }

    std::string nome = lerTexto("Nome: ");
    std::string email = lerTexto("E-mail: ");
    std::string curso = lerTexto("Curso: ");

    Aluno aluno(matricula, nome, email, curso);
    while (!aluno.emailValido()) {
        std::cout << "  E-mail inválido. Ele deve ter \"@\" e um domínio (ex.: nome@email.com)." << std::endl;
        aluno.setEmail(lerTexto("E-mail: "));
    }

    banco.inserirAluno(aluno);
    std::cout << "\nAluno cadastrado com sucesso!" << std::endl;
}

void Sistema::listarAlunos() {
    std::cout << "\n--- LISTA DE ALUNOS ---" << std::endl;
    std::vector<Aluno> alunos = banco.listarAlunos();
    if (alunos.empty()) {
        std::cout << "Nenhum aluno cadastrado." << std::endl;
        return;
    }
    std::cout << coluna("MATRÍCULA", 12) << coluna("NOME", 25)
              << coluna("E-MAIL", 28) << "CURSO" << std::endl;
    for (const Aluno& aluno : alunos) {
        aluno.exibir();
    }
    std::cout << "Total: " << alunos.size() << " aluno(s)." << std::endl;
}

void Sistema::buscarAluno() {
    std::cout << "\n--- BUSCAR ALUNO ---" << std::endl;
    std::string matricula = lerTexto("Matrícula: ");
    Aluno aluno;
    if (banco.buscarAluno(matricula, aluno)) {
        std::cout << coluna("MATRÍCULA", 12) << coluna("NOME", 25)
                  << coluna("E-MAIL", 28) << "CURSO" << std::endl;
        aluno.exibir();
    } else {
        std::cout << "[ERRO] Aluno não encontrado." << std::endl;
    }
}

void Sistema::removerAluno() {
    std::cout << "\n--- REMOVER ALUNO ---" << std::endl;
    std::string matricula = lerTexto("Matrícula: ");
    Aluno aluno;
    if (!banco.buscarAluno(matricula, aluno)) {
        std::cout << "[ERRO] Aluno não encontrado." << std::endl;
        return;
    }
    std::cout << "Aluno: " << aluno.getNome() << std::endl;

    std::string resposta;
    do {
        resposta = lerTexto("Tem certeza? As notas dele também serão apagadas (S/N): ");
        resposta[0] = std::toupper(resposta[0]);
    } while (resposta != "S" && resposta != "N");

    if (resposta == "S" && banco.removerAluno(matricula)) {
        std::cout << "Aluno removido com sucesso." << std::endl;
    } else {
        std::cout << "Remoção cancelada." << std::endl;
    }
}


void Sistema::cadastrarDisciplina() {
    std::cout << "\n--- CADASTRAR DISCIPLINA ---" << std::endl;
    std::string codigo = lerTexto("Código: ");
    for (char& c : codigo) {
        c = std::toupper(c);   
    }

    Disciplina existente;
    if (banco.buscarDisciplina(codigo, existente)) {
        std::cout << "\n[ERRO] Já existe uma disciplina com o código " << codigo << "." << std::endl;
        return;
    }

    std::string nome = lerTexto("Nome: ");
    int cargaHoraria = lerInteiro("Carga horária (horas): ", 1, 400);

    Disciplina disciplina(codigo, nome, cargaHoraria);
    banco.inserirDisciplina(disciplina);
    std::cout << "\nDisciplina cadastrada com sucesso!" << std::endl;
}

void Sistema::listarDisciplinas() {
    std::cout << "\n--- LISTA DE DISCIPLINAS ---" << std::endl;
    std::vector<Disciplina> disciplinas = banco.listarDisciplinas();
    if (disciplinas.empty()) {
        std::cout << "Nenhuma disciplina cadastrada." << std::endl;
        return;
    }
    std::cout << coluna("CÓDIGO", 10) << coluna("NOME", 35) << "CARGA" << std::endl;
    for (const Disciplina& disciplina : disciplinas) {
        disciplina.exibir();
    }
    std::cout << "Total: " << disciplinas.size() << " disciplina(s)." << std::endl;
}


void Sistema::lancarNotas() {
    std::cout << "\n--- LANÇAR NOTAS ---" << std::endl;
    std::string matricula = lerTexto("Matrícula do aluno: ");
    Aluno aluno;
    if (!banco.buscarAluno(matricula, aluno)) {
        std::cout << "[ERRO] Aluno não encontrado." << std::endl;
        return;
    }

    std::string codigo = lerTexto("Código da disciplina: ");
    for (char& c : codigo) {
        c = std::toupper(c);
    }
    Disciplina disciplina;
    if (!banco.buscarDisciplina(codigo, disciplina)) {
        std::cout << "[ERRO] Disciplina não encontrada." << std::endl;
        return;
    }

    std::cout << "Aluno: " << aluno.getNome() << " | Disciplina: " << disciplina.getNome() << std::endl;
    double n1 = lerNota("Nota 1 (peso 3): ");
    double n2 = lerNota("Nota 2 (peso 3): ");
    double n3 = lerNota("Nota 3 (peso 4): ");

    Nota nota(matricula, codigo, n1, n2, n3);
    bool foiInserida = banco.salvarNotas(nota);

    if (foiInserida) {
        std::cout << "\nNotas lançadas com sucesso!" << std::endl;
    } else {
        std::cout << "\nNotas atualizadas com sucesso!" << std::endl;
    }
    std::cout << "Média: " << numero(nota.calcularMedia())
              << " | Situação: " << nota.calcularSituacao() << std::endl;
}

void Sistema::boletimAluno() {
    std::cout << "\n--- BOLETIM DO ALUNO ---" << std::endl;
    std::string matricula = lerTexto("Matrícula: ");
    Aluno aluno;
    if (!banco.buscarAluno(matricula, aluno)) {
        std::cout << "[ERRO] Aluno não encontrado." << std::endl;
        return;
    }

    std::vector<Nota> notas = banco.notasDoAluno(matricula);
    std::cout << "Aluno: " << aluno.getNome() << " (" << aluno.getMatricula() << ")"
              << " - " << aluno.getCurso() << std::endl;
    if (notas.empty()) {
        std::cout << "Nenhuma nota lançada para este aluno." << std::endl;
        return;
    }

    std::cout << coluna("CÓDIGO", 9) << coluna("DISCIPLINA", 28) << coluna("N1", 7)
              << coluna("N2", 7) << coluna("N3", 7) << coluna("MÉDIA", 8) << "SITUAÇÃO" << std::endl;
    for (const Nota& nota : notas) {
        std::cout << coluna(nota.getCodigoDisciplina(), 9)
                  << coluna(nota.getNomeDisciplina(), 28)
                  << coluna(numero(nota.getNota(0)), 7)
                  << coluna(numero(nota.getNota(1)), 7)
                  << coluna(numero(nota.getNota(2)), 7)
                  << coluna(numero(nota.calcularMedia()), 8)
                  << nota.calcularSituacao() << std::endl;
    }
    std::cout << "Média geral do aluno: " << numero(Nota::mediaGeral(notas)) << std::endl;
}

void Sistema::relatorioDisciplina() {
    std::cout << "\n--- RELATÓRIO DA DISCIPLINA ---" << std::endl;
    std::string codigo = lerTexto("Código da disciplina: ");
    for (char& c : codigo) {
        c = std::toupper(c);
    }
    Disciplina disciplina;
    if (!banco.buscarDisciplina(codigo, disciplina)) {
        std::cout << "[ERRO] Disciplina não encontrada." << std::endl;
        return;
    }

    std::vector<Nota> notas = banco.notasDaDisciplina(codigo);
    std::cout << "Disciplina: " << disciplina.getNome() << " (" << disciplina.getCodigo() << ")" << std::endl;
    if (notas.empty()) {
        std::cout << "Nenhuma nota lançada nesta disciplina." << std::endl;
        return;
    }

    double maior = notas[0].calcularMedia();
    double menor = notas[0].calcularMedia();
    int aprovados = 0, recuperacao = 0, reprovados = 0;
    for (const Nota& nota : notas) {
        double media = nota.calcularMedia();
        if (media > maior) maior = media;
        if (media < menor) menor = media;

        std::string situacao = nota.calcularSituacao();
        if (situacao == "Aprovado") {
            aprovados++;
        } else if (situacao == "Recuperação") {
            recuperacao++;
        } else {
            reprovados++;
        }
    }

    Nota::ordenarPorMedia(notas);

    std::cout << "\nRANKING" << std::endl;
    std::cout << coluna("POS", 5) << coluna("MATRÍCULA", 12) << coluna("NOME", 25)
              << coluna("MÉDIA", 8) << "SITUAÇÃO" << std::endl;
    for (size_t i = 0; i < notas.size(); i++) {
        std::cout << coluna(std::to_string(i + 1) + "º", 5)
                  << coluna(notas[i].getMatriculaAluno(), 12)
                  << coluna(notas[i].getNomeAluno(), 25)
                  << coluna(numero(notas[i].calcularMedia()), 8)
                  << notas[i].calcularSituacao() << std::endl;
    }

    int total = notas.size();
    std::cout << "\nRESUMO DA TURMA" << std::endl;
    std::cout << "Total de alunos:   " << total << std::endl;
    std::cout << "Média da turma:    " << numero(Nota::mediaGeral(notas)) << std::endl;
    std::cout << "Maior média:       " << numero(maior) << std::endl;
    std::cout << "Menor média:       " << numero(menor) << std::endl;
    std::cout << "Aprovados:         " << aprovados << " (" << numero(aprovados * 100.0 / total) << "%)" << std::endl;
    std::cout << "Recuperação:       " << recuperacao << " (" << numero(recuperacao * 100.0 / total) << "%)" << std::endl;
    std::cout << "Reprovados:        " << reprovados << " (" << numero(reprovados * 100.0 / total) << "%)" << std::endl;
}
