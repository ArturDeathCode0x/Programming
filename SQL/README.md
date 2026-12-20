# 🗄️ SQL — Estudos e Laboratórios

<img src="https://img.shields.io/badge/SQL-Database-blue?style=for-the-badge&logo=mysql&logoColor=white" />
<img src="https://img.shields.io/badge/Status-Em%20Aprendizado-green?style=for-the-badge" />

## 👨‍💻 Sobre

Este repositório é dedicado aos meus estudos de SQL (Structured Query Language), linguagem utilizada para gerenciar, consultar e manipular bancos de dados relacionais.

Aqui documento meus aprendizados, exercícios e laboratórios práticos, desenvolvendo conhecimentos fundamentais em bancos de dados.

## 📚 Conteúdos estudados

| Conteúdo | Descrição |
|---|---|
| DDL | Criação e alteração de estruturas |
| DML | Inserção, atualização e exclusão de dados |
| DQL | Consultas em bancos de dados |
| DCL | Controle de permissões |
| TCL | Controle de transações |
| SELECT | Consultar informações |
| WHERE | Filtrar registros |
| JOIN | Relacionar tabelas |
| PRIMARY KEY | Chave primária |
| FOREIGN KEY | Chave estrangeira |

## 🧠 Principais comandos SQL

### 1. CREATE DATABASE

Cria um banco de dados.

```sql
CREATE DATABASE estudos;
```

### 2. CREATE TABLE

Cria uma tabela.

```sql
CREATE TABLE Aluno (
    id INT PRIMARY KEY,
    nome VARCHAR(100),
    email VARCHAR(100)
);
```

### 3. INSERT INTO

Insere dados na tabela.

```sql
INSERT INTO Aluno (id, nome, email)
VALUES (1, 'Pedro', 'pedro@email.com');
```

### 4. SELECT

Consulta os dados armazenados.

```sql
SELECT * FROM Aluno;
```

### 5. UPDATE

Atualiza informações.

```sql
UPDATE Aluno
SET nome = 'Joao'
WHERE id = 1;
```

### 6. DELETE

Remove registros.

```sql
DELETE FROM Aluno
WHERE id = 1;
```

## 🎯 Objetivo

Desenvolver conhecimentos em bancos de dados relacionais, consultas SQL e segurança de dados, aplicando os conceitos em projetos e laboratórios práticos.

---

> Cada consulta executada é um novo conhecimento adquirido. Continue estudando, continue evoluindo.

**DeathCode | Segurança da Informação**
