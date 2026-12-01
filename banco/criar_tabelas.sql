

CREATE TABLE IF NOT EXISTS alunos (
    matricula  VARCHAR(20)  PRIMARY KEY,
    nome       VARCHAR(100) NOT NULL,
    email      VARCHAR(120) NOT NULL UNIQUE,
    curso      VARCHAR(80)  NOT NULL
);

CREATE TABLE IF NOT EXISTS disciplinas (
    codigo         VARCHAR(10)  PRIMARY KEY,
    nome           VARCHAR(100) NOT NULL,
    carga_horaria  INTEGER      NOT NULL CHECK (carga_horaria > 0)
);

CREATE TABLE IF NOT EXISTS notas (
    id                 SERIAL PRIMARY KEY,
    matricula_aluno    VARCHAR(20) NOT NULL REFERENCES alunos(matricula) ON DELETE CASCADE,
    codigo_disciplina  VARCHAR(10) NOT NULL REFERENCES disciplinas(codigo) ON DELETE CASCADE,
    nota1  NUMERIC(4,2) NOT NULL CHECK (nota1 >= 0 AND nota1 <= 10),
    nota2  NUMERIC(4,2) NOT NULL CHECK (nota2 >= 0 AND nota2 <= 10),
    nota3  NUMERIC(4,2) NOT NULL CHECK (nota3 >= 0 AND nota3 <= 10),
    UNIQUE (matricula_aluno, codigo_disciplina)
);
