# Algoritmo Genético para Regressão Linear

## Introdução

Este projeto foi desenvolvido como trabalho prático da disciplina de **Algoritmos e Estruturas de Dados** do curso de Engenharia da Computação. O objetivo é implementar um **Algoritmo Genético (AG)** em linguagem C para encontrar os coeficientes `a` e `b` da reta que melhor se ajusta a um conjunto de pontos cartesianos no plano, resolvendo um problema de **regressão linear** por meio de computação evolutiva.

Algoritmos Genéticos são métodos de busca e otimização inspirados nos mecanismos da evolução biológica descritos por Charles Darwin. A ideia central é manter uma **população de soluções candidatas** e, a cada geração, aplicar operadores evolutivos — como seleção, cruzamento (*crossover*) e mutação — para guiar essa população em direção a soluções cada vez melhores. Diferentemente de métodos analíticos exatos, os AGs não exigem que a função objetivo seja diferenciável ou contínua, o que os torna versáteis para uma ampla gama de problemas de otimização.

No contexto deste trabalho, cada indivíduo da população representa uma reta candidata definida por um par de coeficientes `(a, b)`, onde `a` é o coeficiente angular e `b` é o coeficiente linear. A qualidade de cada solução é avaliada por uma função de *fitness* que mede o quão bem a reta representada pelo indivíduo se ajusta aos pontos fornecidos — quanto menor o erro médio entre os pontos e a reta, maior o fitness do indivíduo.

O projeto foi implementado em **C**, com código organizado de forma modular em múltiplos arquivos, seguindo boas práticas de programação estruturada. A compilação é gerenciada por um **Makefile**, e os dados de entrada e saída são tratados por meio de arquivos de configuração.

---

## Problema Proposto

Dado um conjunto de `n` pontos cartesianos `(x, y)` no plano, o problema consiste em encontrar os coeficientes `a` (angular) e `b` (linear) da reta:

```
y = a·x + b
```

que melhor representa a relação entre os pontos, minimizando o erro médio absoluto entre os valores reais `y` e os valores preditos pela reta `ŷ = a·x + b`.

A abordagem utilizada não é analítica — em vez de resolver o sistema de equações da regressão linear clássica, o problema é tratado como um **problema de otimização**, onde se busca o par `(a, b)` que maximiza uma função de *fitness* inversamente proporcional ao erro. Essa escolha é intencional: o objetivo do trabalho é explorar a computação evolutiva como ferramenta de busca em espaços contínuos.

### Entradas

O programa recebe um arquivo `config/input.dat` com o seguinte formato:

```
n m g
x1 y1
x2 y2
...
xn yn
```

Onde:
- `n` — número de pontos cartesianos
- `m` — tamanho da população (número de indivíduos)
- `g` — número de gerações a serem executadas
- `xi yi` — coordenadas de cada ponto

### Saídas

A cada geração, o programa registra no arquivo `config/output.dat` o melhor indivíduo encontrado até aquele momento, no formato:

```
Geracao K: a=X.XXXX b=X.XXXX fitness=X.XXXX erro=X.XXXX
```

Onde `erro` é o erro médio absoluto do melhor indivíduo sobre todos os `n` pontos.

### Função de Fitness

A qualidade de cada indivíduo `(a, b)` é calculada como:

```
MAE = (1/n) · Σ |yi - (a·xi + b)|

fitness = 1 / (1 + √MAE)
```

O erro médio utilizado é o **MAE (Mean Absolute Error)** — média das diferenças absolutas entre os valores reais `y` e os valores preditos pela reta. O fitness varia entre 0 e 1 — quanto mais próximo de 1, melhor o ajuste da reta aos pontos. A raiz quadrada suaviza a penalização para erros grandes, evitando que indivíduos com erros moderados sejam descartados prematuramente nas primeiras gerações.

---

## Ambiente de Criação

O projeto foi desenvolvido e testado no seguinte ambiente:

| Componente | Descrição |
|---|---|
| **Sistema Operacional** | Arch Linux |
| **Linguagem** | C (padrão C11) |
| **Compilador** | GCC 13 |
| **Editor** | Visual Studio Code |
| **Controle de Versão** | Git / GitHub |
| **Build System** | GNU Make |

### Dependências

O projeto utiliza apenas bibliotecas padrão da linguagem C, sem dependências externas:

- `stdio.h` — leitura e escrita de arquivos
- `stdlib.h` — alocação dinâmica de memória e geração de números aleatórios
- `math.h` — funções matemáticas (`fabsf`, `sqrtf`)
- `time.h` — disponível para uso com `srand(time(NULL))` em caso de seed dinâmica

### Compilação

A compilação é feita via `make` a partir da raiz do projeto. O Makefile foi disponibilizado pelo professor **Michel** da disciplina de AEDS, e compila todos os arquivos `.c` da pasta `src/`, gera os objetos em `build/objects/` e o binário final em `build/app`.

```bash
make
```

Para executar o programa após compilar:

```bash
make run
```

Para limpar os arquivos compilados:

```bash
make clean
```

---

## Estrutura Geral do Projeto

```
Aquecimento-AEDS/
├── build/
│   ├── objects/        ← arquivos objeto (.o) gerados na compilação
│   └── app             ← binário executável final
├── config/
│   ├── input.dat       ← arquivo de entrada com configurações e pontos
│   └── output.dat      ← arquivo de saída gerado pelo programa
├── src/
│   ├── main.c          ← ponto de entrada do programa
│   ├── variaveis.h     ← definição das structs e constantes globais
│   ├── arquivos.h      ← declarações das funções de I/O
│   ├── arquivos.c      ← implementação das funções de leitura e escrita
│   ├── populacao.h     ← declarações das funções de população
│   ├── populacao.c     ← implementação da população e fitness
│   ├── algoritmo.h     ← declarações das funções do algoritmo genético
│   └── algoritmo.c     ← implementação do crossover, mutação e gerações
├── .gitignore
└── Makefile            ← disponibilizado pelo professor Michel (AEDS)
```

### Descrição dos Módulos

**`variaveis.h`**
Define as estruturas de dados utilizadas em todo o projeto:
- `config` — armazena os parâmetros de execução (`n`, `m`, `g`)
- `pessoa` — representa um indivíduo da população com os campos `a`, `b` e `fitness`

**`arquivos.c / arquivos.h`**
Responsável por toda a comunicação com o sistema de arquivos:
- `lerconfig()` — lê os parâmetros `n`, `m`, `g` do `input.dat`
- `lerinput()` — lê os `n` pontos cartesianos do `input.dat`
- `output()` — registra o melhor indivíduo de cada geração no `output.dat`
- `limpar_output()` — limpa o `output.dat` antes de iniciar a execução

**`populacao.c / populacao.h`**
Gerencia a população de indivíduos:
- `gerarpopulacao()` — inicializa a população com valores aleatórios de `a` e `b` no intervalo `[-10, 10]`
- `calcularfitness()` — calcula o fitness de cada indivíduo com base no MAE
- `ordenacao()` — ordena a população em ordem decrescente de fitness (bubble sort)

**`algoritmo.c / algoritmo.h`**
Implementa os operadores evolutivos do Algoritmo Genético:
- `procriar()` — realiza o crossover entre os 60% melhores indivíduos, gerando novos filhos para os 40% piores
- `mutacao()` — aplica perturbações aleatórias nos indivíduos, exceto no melhor
- `geracoes()` — controla o laço principal de evolução, escolhendo aleatoriamente entre crossover e mutação a cada geração

**`main.c`**
Ponto de entrada do programa. Inicializa a semente aleatória, aloca memória dinamicamente para os pontos e a população, e orquestra a sequência de execução: leitura → geração → fitness → ordenação → evolução.

---

## Metodologia

O algoritmo segue o fluxo clássico de um Algoritmo Genético, adaptado para o problema de regressão linear. A execução é dividida nas seguintes etapas:

### 1. Inicialização

A população inicial é gerada com `m` indivíduos, cada um com valores de `a` e `b` sorteados aleatoriamente no intervalo `[-10, 10]`. Em seguida, o fitness de cada indivíduo é calculado e a população é ordenada do melhor para o pior.

### 2. Representação dos Indivíduos

Cada indivíduo é representado pela struct `pessoa`, composta por três campos:

```c
typedef struct {
    float a, b, fitness;
} pessoa;
```

Os campos `a` e `b` definem a reta candidata `y = a·x + b`, e `fitness` armazena a qualidade dessa reta em relação ao conjunto de pontos.

### 3. Avaliação de Fitness

O fitness é calculado para cada indivíduo com base no MAE entre os pontos reais e os valores preditos pela reta:

```
MAE = (1/n) · Σ |yi - (a·xi + b)|
fitness = 1 / (1 + √MAE)
```

Valores de fitness próximos de 1 indicam melhor ajuste. A população é reordenada após cada recálculo.

### 4. Seleção

A seleção é implícita pela ordenação — os indivíduos com maior fitness ficam nas primeiras posições do array. Os **60% melhores** são preservados como pais para o crossover, e o **melhor indivíduo** (índice 0) é sempre protegido da mutação, implementando elitismo.

### 5. Crossover

A cada geração em que o operador de crossover é ativado, os índices dos 60% melhores indivíduos são embaralhados pelo algoritmo **Fisher-Yates**, garantindo que nenhum par se repita. Os pares são formados sequencialmente e cada par gera dois filhos:

- **Filho 1:** `a` do pai + `b` da mãe
- **Filho 2:** `a` da mãe + `b` do pai

Os filhos substituem os 40% piores da população.

### 6. Mutação

A cada geração em que o operador de mutação é ativado, cada indivíduo (exceto o melhor) tem **50% de chance** de sofrer mutação. Quando ocorre, um dos coeficientes (`a` ou `b`) é escolhido aleatoriamente e recebe uma perturbação `δ` sorteada no intervalo `[-3, 3]`:

```
populacao[x].a += δ   ou   populacao[x].b += δ
```

### 7. Controle das Gerações

A cada geração, o algoritmo escolhe **aleatoriamente** (50/50) entre aplicar crossover ou mutação — nunca os dois simultaneamente. Essa escolha é controlada por `rand() % 2` dentro do laço principal de `geracoes()`. Ao final de cada geração, o melhor indivíduo é registrado no `output.dat`.

### Fluxo Completo

```
Início
  │
  ├─ Lê configurações e pontos
  ├─ Aloca população
  ├─ Gera população inicial aleatória
  ├─ Calcula fitness inicial
  ├─ Ordena população
  │
  └─ Para cada geração g:
       │
       ├─ rand() % 2 == 0 → Mutação
       │     ├─ Para cada indivíduo (exceto o melhor):
       │     │     └─ 50% chance de perturbar a ou b em [-3, 3]
       │     ├─ Recalcula fitness
       │     └─ Reordena população
       │
       ├─ rand() % 2 == 1 → Crossover
       │     ├─ Embaralha índices dos 60% melhores (Fisher-Yates)
       │     ├─ Forma pares e gera filhos
       │     ├─ Substitui os 40% piores
       │     ├─ Recalcula fitness
       │     └─ Reordena população
       │
       └─ Registra melhor indivíduo no output.dat
Fim
```

---

## Casos de Teste

Todos os testes foram realizados com o mesmo conjunto de parâmetros, variando apenas a semente aleatória (`srand`). O arquivo `input.dat` utilizado contém 500 pontos gerados em torno da reta `y = 2x + 1` com ruído uniforme, e os parâmetros de execução foram:

| Parâmetro | Valor |
|---|---|
| `n` (pontos) | 500 |
| `m` (população) | 500 |
| `g` (gerações) | 10000 |

### Resultados por Seed

| Seed | `a` final | `b` final | Fitness | MAE |
|---|---|---|---|---|
| `27` | 2.0014 | 1.0772 | 0.5011 | 0.9914 |
| `02` | 2.0014 | 1.0772 | 0.5011 | 0.9914 |
| `67` | 2.0013 | 1.0797 | 0.5011 | 0.9914 |
| `2704` | 2.0014 | 1.0786 | 0.5011 | 0.9914 |

### Análise dos Resultados

Em todos os testes o algoritmo convergiu para valores muito próximos do esperado (`a = 2.0`, `b = 1.0`), com erro médio absoluto final em torno de `0.99`. Esse valor de MAE é esperado dado que os pontos foram gerados com ruído uniforme de `±1` — ou seja, o algoritmo encontrou a reta correta e o erro residual é proveniente do próprio ruído nos dados, não de imprecisão do algoritmo.

O fitness final de `0.5011` em todas as seeds confirma a estabilidade do método — independentemente da semente utilizada, o algoritmo convergiu para a mesma região do espaço de busca, demonstrando robustez da implementação.

---

## Análises e Conclusões

### Convergência do Algoritmo

O algoritmo demonstrou convergência consistente em todos os testes realizados. Em geral, as maiores melhorias de fitness ocorrem nas primeiras centenas de gerações, onde a população ainda possui alta diversidade. Com o passar das gerações, os indivíduos tendem a se tornar cada vez mais similares entre si, fazendo com que os avanços ocorram em saltos esporádicos — comportamento típico de Algoritmos Genéticos com população homogênea.

Foi observado que o algoritmo frequentemente estabiliza o melhor indivíduo por longas sequências de gerações consecutivas sem melhora, para então dar um pequeno salto quando uma mutação favorável ou um crossover produtivo ocorre. Esse padrão é esperado e não indica falha — indica que o algoritmo está explorando regiões cada vez mais refinadas do espaço de busca.

### Impacto da Semente Aleatória

Apesar de cada seed produzir uma trajetória de evolução diferente — com momentos de melhora em gerações distintas — todas as quatro seeds testadas convergiram para resultados praticamente idênticos ao final das 10000 gerações. Isso indica que o espaço de busca do problema é bem comportado para os parâmetros utilizados, e que o algoritmo é capaz de encontrar boas soluções independentemente do ponto de partida.

### Qualidade da Solução

Os valores finais encontrados (`a ≈ 2.001`, `b ≈ 1.078`) são muito próximos dos coeficientes reais da reta geradora (`a = 2.0`, `b = 1.0`). O desvio residual em `b` é explicado pelo ruído presente nos dados — com 500 pontos e ruído de `±1`, é matematicamente esperado que a melhor reta ajustada não passe exatamente por `b = 1.0`. O MAE final de `~0.99` reflete exatamente o nível de ruído introduzido na geração dos pontos.

### Limitações Observadas

- **Convergência prematura:** com populações menores (ex: `m = 20`), o algoritmo tende a convergir prematuramente antes de encontrar a solução ótima, pois a diversidade genética se esgota rapidamente. Com `m = 500` esse problema é amenizado significativamente.
- **Escolha aleatória entre operadores:** a decisão de aplicar crossover ou mutação é feita com 50% de probabilidade para cada, sem adaptação ao estado da população. Uma estratégia adaptativa poderia melhorar a eficiência da busca.
- **Mutação de magnitude fixa:** a perturbação da mutação é sorteada sempre no intervalo `[-3, 3]`, independentemente de quão próximo da solução ótima o algoritmo já está. Uma mutação com magnitude decrescente ao longo das gerações poderia permitir um ajuste mais fino nas etapas finais.

### Conclusão

O Algoritmo Genético implementado se mostrou eficaz para o problema de regressão linear proposto, encontrando coeficientes muito próximos dos valores reais em todas as configurações testadas. A modularização do código em arquivos separados por responsabilidade facilitou o desenvolvimento, a depuração e a manutenção do projeto. Os resultados obtidos confirmam que técnicas de computação evolutiva são uma alternativa viável para problemas de otimização contínua, mesmo quando soluções analíticas exatas estão disponíveis.

---

## Instalação e Configuração

### Pré-requisitos

- GCC instalado (`gcc --version` para verificar)
- GNU Make instalado (`make --version` para verificar)
- Git instalado (`git --version` para verificar)

No Arch Linux, caso necessário:

```bash
sudo pacman -S gcc make git
```

### Clonando o Repositório

```bash
git clone https://github.com/V1eiraz/Aquecimento-AEDS.git
cd Aquecimento-AEDS
```

### Configurando o Input

Antes de executar, edite o arquivo `config/input.dat` com os seus dados. O formato esperado é:

```
n m g
x1 y1
x2 y2
...
xn yn
```

Exemplo com 10 pontos, população de 20 indivíduos e 1000 gerações:

```
10 20 1000
1.0 3.1
2.0 5.2
3.0 6.8
4.0 9.1
5.0 11.3
6.0 13.0
7.0 15.4
8.0 17.2
9.0 18.9
10.0 21.1
```

### Compilando e Executando

```bash
# Compilar
make

# Executar
make run

# Limpar arquivos compilados
make clean
```

### Verificando os Resultados

Após a execução, os resultados estarão disponíveis em `config/output.dat`, com uma linha por geração no formato:

```
Geracao K: a=X.XXXX b=X.XXXX fitness=X.XXXX erro=X.XXXX
```
