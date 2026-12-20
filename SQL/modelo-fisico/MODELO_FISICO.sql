-- ============================================
-- Discente: Pedro Artur Carvalho da Silva
-- Curso: Segurança da Informação
-- Semestre: Segundo semestre
-- Cadeira: Modelagem e Normalização de Banco de Dados Relacional
-- ============================================

-- ============================================
-- SISTEMA DE BIBLIOTECA
-- Modelo físico - SQL
-- ============================================

-- TABELA ALUNO
CREATE TABLE Aluno (
    Id_Matricula INT PRIMARY KEY,
    Nome_Aluno VARCHAR(50) NOT NULL,
    Email_Aluno VARCHAR(50),
    Telefone_Aluno VARCHAR(20),
    Curso_Aluno INT,
    Data_Ingresso DATE,
    Data_Nascimento DATE
);

-- TABELA LIVRO
CREATE TABLE Livro (
    Codigo_Livro INT PRIMARY KEY,
    Titulo_Livro VARCHAR(150) NOT NULL,
    Autor_Livro VARCHAR(50),
    Genero_Livro VARCHAR(50),
    Ano_Publicacao SMALLINT,
    Editora_Livro VARCHAR(50),
    ISBN VARCHAR(50)
);

-- TABELA EXEMPLAR
CREATE TABLE Exemplar (
    Id_Exemplar INT PRIMARY KEY,
    Codigo_Livro INT NOT NULL,
    Status_Exemplar BOOLEAN,
    Data_Cadastro DATE,

    FOREIGN KEY (Codigo_Livro)
        REFERENCES Livro(Codigo_Livro)
);

-- TABELA EMPRESTIMO
CREATE TABLE Emprestimo (
    Id_Emprestimo INT PRIMARY KEY,
    Id_Matricula INT NOT NULL,
    Id_Exemplar INT NOT NULL,
    Data_Emprestimo DATE,
    Data_Prevista_Devolucao DATE,
    Data_Devolucao DATE,
    Status_Emprestimo BOOLEAN,

    FOREIGN KEY (Id_Matricula)
        REFERENCES Aluno(Id_Matricula),

    FOREIGN KEY (Id_Exemplar)
        REFERENCES Exemplar(Id_Exemplar)
);




