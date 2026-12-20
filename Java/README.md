<h1 align="center">☕ Java: Fundamentos</h1>
<h3 align="center">Estruturas condicionais: if / else</h3>

<p align="center">
  Aprenda a fazer o seu programa <b>tomar decisões</b>, testando cada exemplo na prática 💙
</p>

<p align="center">
  <img src="java.png">
</p>

---

## 🌱 Sobre este material

Todo programa precisa tomar decisões: *"se a nota for maior que 7, aprovado; senão, recuperação"*.
No Java, quem faz isso é o **`if` / `else`**.

Aqui não tem muita teoria. Cada tópico traz **um código para você copiar, rodar e modificar**,
porque a gente só aprende de verdade praticando. 🧪

## 🎯 O que você vai aprender

- ✅ Usar `if`, `else` e `else if`
- ✅ Comparar valores com operadores (`==`, `>`, `<=`...)
- ✅ Combinar condições com `&&`, `||` e `!`
- ✅ Fazer decisões dentro de decisões (`if` aninhado)
- ✅ Escrever um `if` curto com o operador ternário
- ✅ Evitar os erros mais comuns de quem está começando

## 🧰 Antes de começar

Você precisa do **JDK 17 ou superior** instalado. Para conferir, abra o terminal e digite:

```bash
java -version
```

### ▶️ Como rodar os exemplos

1. Crie um arquivo chamado `Main.java`
2. Cole o código do exemplo
3. No terminal, dentro da pasta do arquivo, execute:

```bash
java Main.java
```

> 💡 Se aparecerem símbolos estranhos no lugar de acentos (`?`), é só o terminal.
> O código está certo! No Windows, rode `chcp 65001` antes para resolver.

---

## 1️⃣ `if`: se isso for verdade, faça aquilo

```java
public class Main {
    public static void main(String[] args) {
        int idade = 20;

        if (idade >= 18) {
            System.out.println("Pode tirar a CNH! 🚗");
        }
    }
}
```

**Saída:** `Pode tirar a CNH! 🚗`

🧪 **Teste você mesmo:** troque a idade para `15` e rode de novo. O que aparece?
(Nada! Quando a condição é falsa, o bloco simplesmente é ignorado.)

---

## 2️⃣ `if` / `else`: duas opções

```java
public class Main {
    public static void main(String[] args) {
        double nota = 6.5;

        if (nota >= 7) {
            System.out.println("Aprovado! 🎉");
        } else {
            System.out.println("Em recuperação 📚");
        }
    }
}
```

**Saída:** `Em recuperação 📚`

O `else` é o "senão": roda quando a condição do `if` é **falsa**.

---

## 3️⃣ `else if`: várias opções

```java
public class Main {
    public static void main(String[] args) {
        int pontos = 85;

        if (pontos >= 90) {
            System.out.println("Conceito A");
        } else if (pontos >= 80) {
            System.out.println("Conceito B");
        } else if (pontos >= 70) {
            System.out.println("Conceito C");
        } else {
            System.out.println("Conceito D");
        }
    }
}
```

**Saída:** `Conceito B`

> ⚠️ O Java lê de cima para baixo e **para no primeiro `if` verdadeiro**.
> Por isso a ordem das condições importa!

---

## 4️⃣ Operadores

### Comparação

| Operador | Significa | Exemplo | Resultado |
|:--------:|-----------|---------|:---------:|
| `==` | igual a | `5 == 5` | `true` |
| `!=` | diferente de | `5 != 3` | `true` |
| `>` | maior que | `3 > 5` | `false` |
| `<` | menor que | `3 < 5` | `true` |
| `>=` | maior ou igual | `5 >= 5` | `true` |
| `<=` | menor ou igual | `6 <= 5` | `false` |

### Lógicos

| Operador | Nome | Quando é verdadeiro |
|:--------:|------|---------------------|
| `&&` | E | as **duas** condições são verdadeiras |
| `\|\|` | OU | **pelo menos uma** é verdadeira |
| `!` | NÃO | inverte o valor (`!true` vira `false`) |

```java
public class Main {
    public static void main(String[] args) {
        int temperatura = 25;
        boolean choveu = false;

        if (temperatura > 20 && !choveu) {
            System.out.println("Dia ótimo para sair! ☀️");
        }
    }
}
```

🧪 **Teste você mesmo:** mude `choveu` para `true`. O que acontece?

---

## 5️⃣ `if` aninhado: decisão dentro de decisão

```java
public class Main {
    public static void main(String[] args) {
        String usuario = "pedro";
        String senha = "1234";

        if (usuario.equals("pedro")) {
            if (senha.equals("1234")) {
                System.out.println("Login realizado! ✅");
            } else {
                System.out.println("Senha incorreta.");
            }
        } else {
            System.out.println("Usuário não encontrado.");
        }
    }
}
```

> 🔐 Isso é a base de uma tela de login. Em sistemas reais a senha nunca fica escrita
> no código nem é comparada em texto puro, mas o raciocínio da decisão é este.

---

## 6️⃣ Operador ternário: `if` de uma linha

```java
public class Main {
    public static void main(String[] args) {
        int n = 7;

        String tipo = (n % 2 == 0) ? "par" : "ímpar";

        System.out.println(n + " é " + tipo);
    }
}
```

**Saída:** `7 é ímpar`

O formato é: `condição ? valorSeVerdadeiro : valorSeFalso`.
Use só para decisões **simples**, senão o código fica difícil de ler.

---

## 7️⃣ Lendo do teclado com `Scanner`

Agora o programa decide com base no que **você digita**:

```java
import java.util.Scanner;

public class Main {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        System.out.print("Digite sua nota: ");
        double nota = sc.nextDouble();

        if (nota >= 7) {
            System.out.println("Aprovado! 🎉");
        } else if (nota >= 5) {
            System.out.println("Recuperação 📚");
        } else {
            System.out.println("Reprovado 😕");
        }

        sc.close();
    }
}
```

---

## 🚨 Erros comuns (cuidado!)

**1. Usar `=` no lugar de `==`**

```java
if (idade = 18) { }   // ❌ erro: isso atribui, não compara
if (idade == 18) { }  // ✅
```

**2. Comparar `String` com `==`**

```java
if (nome == "pedro") { }       // ❌ pode falhar sem avisar
if (nome.equals("pedro")) { }  // ✅ sempre use equals para textos
```

**3. Ponto e vírgula logo depois do `if`**

```java
if (nota >= 7);   // ❌ o ; encerra o if, e o bloco abaixo roda SEMPRE
{
    System.out.println("Aprovado!");
}
```

**4. Esquecer as chaves `{ }`**

Sem chaves, o `if` só controla a **primeira linha** abaixo dele.
Use sempre as chaves, mesmo para uma linha só.

---

## 💪 Mão na massa: exercícios

Tente resolver **antes** de olhar a resposta. É assim que fixa! 🧠

1. **Par ou ímpar:** dado um número, mostre se ele é par ou ímpar.
2. **Maior de três:** dados `a`, `b` e `c`, mostre qual é o maior.
3. **Ano bissexto:** dado um ano, diga se é bissexto. *(Dica: divisível por 4 e não por 100, ou divisível por 400.)*
4. **Situação do aluno:** leia uma média e mostre *Aprovado* (≥ 7), *Recuperação* (≥ 5) ou *Reprovado*.

<details>
<summary>👀 Ver respostas</summary>

**1. Par ou ímpar**

```java
int n = 7;

if (n % 2 == 0) {
    System.out.println("Par");
} else {
    System.out.println("Ímpar");
}
```

**2. Maior de três**

```java
int a = 5, b = 9, c = 3;
int maior = a;

if (b > maior) {
    maior = b;
}
if (c > maior) {
    maior = c;
}

System.out.println("Maior: " + maior);
```

**3. Ano bissexto**

```java
int ano = 2024;

if ((ano % 4 == 0 && ano % 100 != 0) || ano % 400 == 0) {
    System.out.println(ano + " é bissexto");
} else {
    System.out.println(ano + " não é bissexto");
}
```

**4. Situação do aluno**

É o exemplo do tópico 7 (Scanner). Experimente trocar as notas de corte!

</details>

---

## 🗺️ Próximos passos

- [ ] Estrutura `switch`
- [ ] Laços de repetição: `for` e `while`
- [ ] Métodos (funções)
- [ ] Vetores (arrays)

> 🚧 Material em construção: cresce junto com os meus estudos!

---

<p align="center">
  Feito com ☕ e 💙 por <a href="https://github.com/ArturDeathCode0x">Pedro Artur</a>
</p>
