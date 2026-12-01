

INSERT INTO alunos (matricula, nome, email, curso) VALUES
    ('20259001', 'Bruno Lima',      'bruno.lima@email.com',    'Ciência da Computação'),
    ('20259002', 'Carla Mendes',    'carla.mendes@email.com',  'Sistemas de Informação'),
    ('20259003', 'Diego Santos',    'diego.santos@email.com',  'Ciência da Computação'),
    ('20259004', 'Fernanda Rocha',  'fernanda.rocha@email.com','Engenharia de Software');

INSERT INTO disciplinas (codigo, nome, carga_horaria) VALUES
    ('BD101',  'Banco de Dados',       60),
    ('EST201', 'Estrutura de Dados',   80);

INSERT INTO notas (matricula_aluno, codigo_disciplina, nota1, nota2, nota3) VALUES
    ('20259001', 'BD101',  9.0, 8.5, 9.5),
    ('20259002', 'BD101',  6.0, 5.5, 7.0),
    ('20259003', 'BD101',  3.0, 4.5, 5.0),
    ('20259004', 'BD101',  7.5, 8.0, 6.5),
    ('20259001', 'EST201', 7.0, 6.0, 8.0),
    ('20259004', 'EST201', 10.0, 9.0, 9.5);
