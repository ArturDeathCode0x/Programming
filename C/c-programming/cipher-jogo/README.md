# CIPHER — Adivinhe o Número do Vilão

Jogo de terminal em **C99** inspirado em Fallout / Mass Effect. Você foi capturado pelo vilão **Cipher** e, para escapar, precisa hackear o terminal dele descobrindo o código de acesso secreto. O jogo tem dois modos, três níveis de dificuldade, ranking salvo em arquivo, histórico de palpites colorido (quente/frio) e várias animações de terminal.

**Autor:** Pedro Artur Carvalho — Segurança da Informação (Senac)

## Funcionalidades

| Item | Descrição |
|---|---|
| Menu principal (`switch`) | 1 Jogar · 2 Modo IA · 3 Ver ranking · 0 Sair |
| Modo 1 — humano adivinha | O computador sorteia o número com `rand()`/`srand(time(NULL))` e dá dicas "maior" / "menor". Limite de tentativas calculado por `ceil(log2(máximo))`. |
| Modo 2 — IA adivinha | O humano pensa num número e responde `>`, `<` ou `=`. O computador usa **busca binária de verdade** (nunca chuta 1, 2, 3...). |
| Dificuldade | Fácil (1–100, 7 tentativas) · Médio (1–1000, 10) · Difícil (1–10000, 14) |
| Ranking | Até 10 melhores (menos tentativas primeiro), salvo em `ranking.txt` com `fopen`/`fprintf`/`fscanf` e carregado ao iniciar |
| Histórico de palpites | Mostra todos os palpites da partida, coloridos por temperatura: QUENTÍSSIMO, quente, morno, frio, gelado |
| Validação de entrada | Texto, número fora do intervalo ou linha longa demais não travam o jogo (`fgets` + `strtol` + `while (getchar() != '\n')`) |
| Animações | Efeito de digitação (`escreverLento`), barras de progresso "hackeando", provocações do Cipher, cores ANSI |

## Estrutura do projeto

```
ProjetoX1/
├── main.c                 # main enxuta: carrega ranking, tela start, laço do menu
├── Makefile
├── README.md
├── ascii/                 # título JOGO + CIPHER e botão play em ASCII
│   └── titulo.c / titulo.h
├── cores/                 # biblioteca de cores ANSI
│   └── cores.c / cores.h
├── efeitos/               # efeito de digitação (escreverLento)
│   └── efeitoescrita.c / efeitoescrita.h
└── jogo/                  # lógica do jogo
    ├── menu.c / .h        # tela start, menu principal (switch)
    ├── humano.c / .h      # modo 1
    ├── ia.c / .h          # modo 2 (busca binária)
    ├── dificuldade.c / .h # níveis e cálculo de tentativas via log2
    ├── ranking.c / .h     # struct Jogador, inserção ordenada, arquivo
    ├── entrada.c / .h     # leitura segura (linha, inteiro, trim)
    └── ui.c / .h          # animações: barra, fala lenta, quente/frio
```

## Compilação

Requer `gcc`. O projeto usa apenas `stdio.h`, `stdlib.h`, `string.h`, `time.h`, `ctype.h` e `math.h` (por isso o `-lm`).

```bash
make
./cipher
```

Ou, sem `make`:

```bash
gcc -std=c99 -Wall -Wextra -pedantic -I. -Icores \
    main.c ascii/titulo.c cores/cores.c efeitos/efeitoescrita.c jogo/*.c \
    -o cipher -lm
./cipher
```

Compila sem nenhum aviso com `-Wall -Wextra -pedantic`. Use um terminal com UTF-8 e suporte a cores ANSI (qualquer terminal Linux).

## Como jogar

1. Digite `start` na tela inicial (qualquer outra coisa sai).
2. Escolha o nível de segurança (1 fácil, 2 médio, 3 difícil).
3. **Modo 1:** digite palpites. A cada rodada o histórico mostra se você está quente ou frio. Acertando, informe seu nome e entre no ranking.
4. **Modo 2:** pense num número. Para cada chute do computador responda `>` (meu número é maior), `<` (é menor) ou `=` (acertou). Se você se contradizer, o Cipher percebe.

## Estruturas de dados escolhidas

- **`struct Jogador { char nome[50]; int tentativas; }`** — um registro do ranking.
- **`struct Ranking { Jogador lista[10]; int total; }`** — vetor fixo de 10 posições mantido **sempre ordenado**. Fica na `main` e é passado por ponteiro (nenhum vetor global). Tamanho pequeno e fixo: inserção ordenada simples e sem alocação.
- **Vetor dinâmico de palpites (`malloc`/`free`)** — uma posição por tentativa permitida (7, 10 ou 14), criado no início da partida e liberado ao final, inclusive se a entrada acabar no meio.
- **`struct Dificuldade`** — nome, maior número e limite de tentativas da partida.
- **Dois inteiros `inicio` e `fim`** — intervalo ainda possível no modo IA.

## Fluxograma — `jogarHumano()`

```mermaid
flowchart TD
    A([Início jogarHumano]) --> B[Escolher dificuldade]
    B --> C[Alocar histórico e sortear segredo]
    C --> D[Ler palpite validado]
    D --> E[Guardar no histórico e contar tentativa]
    E --> F{Palpite == segredo?}
    F -- Sim --> G[Pedir nome e inserir no ranking]
    G --> H[Salvar ranking.txt]
    F -- Não --> I{Tentativas == limite?}
    I -- Sim --> J[Revelar o número]
    I -- Não --> K[Dica maior/menor e histórico colorido]
    K --> D
    H --> L[Liberar histórico]
    J --> L
    L --> M([Fim])
```

## Fluxograma — busca binária do Modo IA (`jogarIA()`)

```mermaid
flowchart TD
    A([Início jogarIA]) --> B[inicio = 1, fim = máximo]
    B --> C{inicio > fim?}
    C -- Sim --> D[Humano mentiu: Cipher acusa]
    C -- Não --> E[meio = inicio + fim-inicio / 2]
    E --> F[Perguntar: seu número é meio?]
    F --> G{Resposta}
    G -- igual --> H[Mostrar quantidade de chutes]
    G -- maior --> I[inicio = meio + 1]
    G -- menor --> J[fim = meio - 1]
    I --> C
    J --> C
    D --> K([Fim])
    H --> K
```

## Análise de Complexidade

> O enunciado colado não trazia a lista de perguntas do projeto; abaixo estão as análises naturais deste jogo. Se o professor pediu perguntas específicas, basta adicionar aqui.

**1. Qual a complexidade da busca binária do Modo IA?**
A cada chute o intervalo `[inicio, fim]` cai pela metade, então o número de chutes é no máximo `⌊log₂ n⌋ + 1`. Complexidade de tempo **O(log n)** e de espaço **O(1)** (só `inicio`, `fim` e `meio`). Para n = 1000 são no máximo 10 chutes, o que bate com `⌈log₂ 1000⌉ = 10`; para n = 100 são 7 e para n = 10000 são 14 (testado no pior caso: segredo 10000 acertado em 14 chutes).

**2. E se o computador usasse força bruta (1, 2, 3...)?**
No pior caso seriam **O(n)** chutes (1000 para n = 1000), contra 10 da busca binária. Por isso o limite de tentativas é calculado com `ceil(log2(maximo))`.

**3. Qual a complexidade de inserir no ranking?**
A busca da posição e o deslocamento dos elementos custam **O(k)**, com k = 10 (tamanho máximo do ranking). Como k é uma constante, na prática é **O(1)**. Exibir, salvar e carregar também são O(k).

**4. Por que não ordenar com um algoritmo "de verdade"?**
O vetor já está ordenado antes de cada inserção, então a inserção ordenada basta. Reordenar tudo (por exemplo com `qsort`) custaria **O(k log k)** a cada vitória sem necessidade.

**5. Qual o custo do histórico de palpites?**
Espaço **O(t)**, com t = limite de tentativas (no máximo 14). Cada palpite é guardado uma vez e o histórico é exibido por completo a cada rodada, o que custa **O(t²)** no total da partida, ainda desprezível.

**6. A validação de entrada altera a complexidade?**
Não. Cada leitura é **O(L)**, com L = tamanho da linha (no máximo 31 caracteres para números), e linhas maiores que o buffer são descartadas com `getchar()`.

## Observações

- O ranking é único para os três níveis (a struct `Jogador` tem apenas nome e tentativas, como pede o enunciado).
- `srand(time(NULL))` é chamado uma única vez na `main`, para que duas partidas seguidas não repitam o mesmo número.
- Para zerar o ranking: `make clean` (ou apague `ranking.txt`).
