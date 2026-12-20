# Sistema de Biblioteca — Modelagem de Banco de Dados

Projeto acadêmico de modelagem e normalização de um banco de dados relacional para um sistema de biblioteca, contemplando as etapas de modelo conceitual, modelo lógico e modelo físico.

## Informações acadêmicas

| Campo | Valor |
|---|---|
| Discente | Pedro Artur Carvalho da Silva |
| Curso | Segurança da Informação |
| Semestre | 2º semestre |
| Disciplina | Modelagem e Normalização de Banco de Dados Relacional |

## Sobre o projeto

O projeto modela um sistema de biblioteca com as entidades principais:

- **Aluno** — cadastro de alunos (matrícula, nome, contato, curso, datas)
- **Livro** — acervo (título, autor, editora, ano, ISBN, categoria)
- **Funcionário** — equipe da biblioteca (cargo, setor, contato)
- **Empréstimo** — controle de empréstimos (aluno, livro, funcionário, datas, status)

## Estrutura do repositório

```text
sql-biblioteca/
├── README.md
├── modelo-conceitual/
│   ├── BIBLIOTECA.jpg              # Diagrama conceitual (DER)
│   ├── Modelo_Conceitual3.brM       # Arquivo fonte (BRModelo)
│   └── Screenshot_2026-12-12_12-08-31.png
├── modelo-logico/
│   ├── modelo_logico.jpg            # Diagrama lógico
│   ├── LOGICO_1.brM                 # Arquivo fonte (BRModelo)
│   └── Screenshot_2026-12-12_16-21-53.png
├── modelo-fisico/
│   └── MODELO_FISICO.sql            # DDL das tabelas
├── scripts/
│   ├── BIBLIOTECA_COMPLETO.sql      # Script completo (DDL)
│   └── INSERTS_E_RELATORIO.sql      # Inserts e consultas de exemplo
└── docs/
    └── Screenshot_2026-12-12_12-21-35.png
```

## Modelo conceitual

![Modelo conceitual](modelo-conceitual/BIBLIOTECA.jpg)

## Modelo lógico

![Modelo lógico](modelo-logico/modelo_logico.jpg)

## Como executar

1. Crie um banco de dados no seu SGBD (MySQL/MariaDB).
2. Execute o script do modelo físico para criar as tabelas:
   ```sql
   source modelo-fisico/MODELO_FISICO.sql;
   ```
3. (Opcional) Execute o script completo e os inserts/consultas:
   ```sql
   source scripts/BIBLIOTECA_COMPLETO.sql;
   source scripts/INSERTS_E_RELATORIO.sql;
   ```

> Os arquivos `.brM` podem ser abertos no [BRModelo](https://www.brmodeloweb.com/) para visualizar/editar os diagramas.

## Tecnologias

- SQL (DDL/DML)
- BRModelo (modelagem conceitual e lógica)
