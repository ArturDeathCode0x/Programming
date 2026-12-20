-- ============================================
-- Discente: Pedro Artur Carvalho da Silva
-- Curso: Segurança da Informação
-- Semestre: Segundo semestre
-- Cadeira: Modelagem e Normalização de Banco de Dados Relacional
-- ============================================
-- ============================================
-- SISTEMA DE BIBLIOTECA
-- Inserção de dados e relatório de empréstimos
-- (executar após MODELO_FISICO.sql)
-- ============================================

-- ALUNOS
INSERT INTO Aluno (Id_Matricula, Nome_Aluno, Email_Aluno, Telefone_Aluno, Curso_Aluno, Data_Ingresso, Data_Nascimento) VALUES
(2026001, 'Ana Beatriz Souza',  'ana.souza@email.com',   '(81) 99999-1111', 1, '2026-02-01', '2005-03-14'),
(2026002, 'Bruno Lima',         'bruno.lima@email.com',  '(81) 99999-2222', 1, '2026-02-01', '2004-07-22'),
(2026003, 'Carla Mendes',       'carla.mendes@email.com','(81) 99999-3333', 2, '2025-08-01', '2003-11-05'),
(2026004, 'Daniel Ferreira',    'daniel.f@email.com',    '(81) 99999-4444', 2, '2025-08-01', '2005-01-30'),
(2026005, 'Pedro Artur Carvalho da Silva', 'pedro.artur@email.com', '(81) 99999-5555', 3, '2026-02-01', '2006-01-01');

-- LIVROS
INSERT INTO Livro (Codigo_Livro, Titulo_Livro, Autor_Livro, Genero_Livro, Ano_Publicacao, Editora_Livro, ISBN) VALUES
(101, 'Sistemas de Banco de Dados',          'Elmasri e Navathe',  'Tecnologia', 2018, 'Pearson',  '978-8543025001'),
(102, 'Projeto de Banco de Dados',           'Carlos A. Heuser',   'Tecnologia', 2009, 'Bookman',  '978-8577804528'),
(103, 'Redes de Computadores',               'Andrew Tanenbaum',   'Tecnologia', 2011, 'Pearson',  '978-8576059240'),
(104, 'Seguranca da Informacao',             'Marcos Sêmola',      'Tecnologia', 2014, 'Elsevier', '978-8535271782');

-- EXEMPLARES (status TRUE = disponível, FALSE = emprestado)
INSERT INTO Exemplar (Id_Exemplar, Codigo_Livro, Status_Exemplar, Data_Cadastro) VALUES
(1, 101, FALSE, '2026-01-10'),
(2, 101, FALSE, '2026-01-10'),
(3, 102, FALSE, '2026-01-10'),
(4, 103, FALSE, '2026-01-12'),
(5, 104, TRUE,  '2026-01-12'),
(6, 102, FALSE, '2026-01-15');

-- EMPRESTIMOS
-- (o mesmo livro 101 é emprestado a alunos diferentes;
--  o mesmo aluno 2026001 pega livros diferentes)
INSERT INTO Emprestimo (Id_Emprestimo, Id_Matricula, Id_Exemplar, Data_Emprestimo, Data_Prevista_Devolucao, Data_Devolucao, Status_Emprestimo) VALUES
(1, 2026001, 1, '2026-12-01', '2026-12-08', NULL, TRUE),
(2, 2026002, 2, '2026-12-02', '2026-12-09', NULL, TRUE),
(3, 2026001, 3, '2026-12-03', '2026-12-10', NULL, TRUE),
(4, 2026003, 4, '2026-12-05', '2026-12-12', NULL, TRUE),
(5, 2026004, 5, '2026-11-20', '2026-11-27', '2026-11-26', FALSE),
(6, 2026005, 6, '2026-12-10', '2026-12-17', NULL, TRUE);

-- ============================================
-- RELATÓRIO DE EMPRÉSTIMOS
-- ============================================
SELECT
    e.Data_Emprestimo           AS "Data Empréstimo",
    l.Codigo_Livro              AS "Código do Livro",
    l.Titulo_Livro              AS "Nome do Livro",
    a.Id_Matricula              AS "Matrícula",
    a.Nome_Aluno                AS "Nome do Aluno",
    e.Data_Prevista_Devolucao   AS "Data Prevista de Devolução"
FROM Emprestimo e
JOIN Aluno    a ON a.Id_Matricula = e.Id_Matricula
JOIN Exemplar x ON x.Id_Exemplar  = e.Id_Exemplar
JOIN Livro    l ON l.Codigo_Livro = x.Codigo_Livro
ORDER BY e.Data_Emprestimo;
