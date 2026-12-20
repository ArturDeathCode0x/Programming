<h1 align="center">🗄️ SQL na Prática</h1>

<p align="center">
  <img src="banco-de-dados.png" alt="Banco de dados e SQL" width="600">
</p>

<p align="center">
  <img src="https://img.shields.io/badge/SQL-4479A1?style=for-the-badge&logo=mysql&logoColor=white">
  <img src="https://img.shields.io/badge/MySQL-005C84?style=for-the-badge&logo=mysql&logoColor=white">
  <img src="https://img.shields.io/badge/PostgreSQL-316192?style=for-the-badge&logo=postgresql&logoColor=white">
  <img src="https://img.shields.io/badge/status-em%20constru%C3%A7%C3%A3o-ff69b4?style=for-the-badge">
</p>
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
