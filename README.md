# Apagão na Cidade

Jogo de console em C onde a cidade ficou sem energia e você precisa religar os bairros à usina construindo cabos. Cada cabo tem um custo, e o objetivo é deixar todos os bairros com luz gastando o mínimo possível.

Feito para a disciplina de Estruturas de Dados 2 (UTFPR, ADS), usando grafos.

## Como o jogo funciona

A cidade é um grafo: os **bairros** são os vértices e os **cabos possíveis** são as arestas, cada uma com um custo em R$.

```
                    Usina(0)
                  R$4 /    \ R$7
                     /      \
             Centro(1)--R$3--Vila Nova(2)
              |     \            |
           R$6|      \R$10       |R$5
              |       \          |
          Jardim(3)--R$2--Industrial(4)
              |            /     |
           R$8|      R$9  /      |R$6
              |          /       |
         Lago Azul(5)--R$4--Alto da Serra(6)
```

Você escolhe quais cabos construir. No fim, todos os bairros precisam estar ligados à Usina.

## Regra da energia

A energia **sai da Usina**. Um bairro só tem luz se existir um caminho de cabos construídos até a Usina. Quem verifica isso é a busca em profundidade: ela sai da Usina, anda só pelos cabos construídos e marca todos os bairros que alcança.

> Ligar dois bairros apagados entre si não acende nenhum dos dois.

### Por que alguns bairros acendem juntos?

Exemplo seguindo a opção 3 (solução mais barata). Ela mostra os cabos na ordem do número do bairro, e não na ordem em que a energia chega.

**Passos 1 e 2:** `0-1` e `1-2`

```
Usina ===== Centro ===== Vila Nova
 LUZ         LUZ           LUZ
```

**Passo 3:** `4-3` (Industrial e Jardim)

```
Usina ===== Centro ===== Vila Nova          Industrial ===== Jardim
 LUZ         LUZ           LUZ               APAGADO         APAGADO
                                                 ^
                                  nenhum caminho até a Usina
```

**Passo 4:** `2-4` (Vila Nova e Industrial)

```
Usina ===== Centro ===== Vila Nova ===== Industrial ===== Jardim
 LUZ         LUZ           LUZ              LUZ            LUZ
                                             ^               ^
                                acendem JUNTOS: agora existe caminho até a Usina
```

O mesmo acontece com `6-5` (Alto da Serra e Lago Azul): os dois só acendem quando entra o `4-6`.

| Situação | Resultado |
|---|---|
| Cabo liga um bairro **com luz** a um apagado | o apagado acende |
| Cabo liga **dois bairros apagados** | nenhum acende |
| Um desses bairros depois se liga a quem tem luz | **os dois acendem juntos** |

### Como o código decide isso

```
visitado = [0, 0, 0, 0, 0, 0, 0]      todos começam sem visita

buscaProfundidade(rede, Usina)        sai da Usina pelos cabos construídos

visitado = [1, 2, 3, 0, 0, 0, 0]      número = a busca chegou = LUZ
            U  C  V  J  I  L  A       0      = a busca não chegou = APAGADO
```

## Solução mais barata

A opção 3 mostra a rede de menor custo que liga todos os bairros à Usina (árvore geradora mínima, com o algoritmo de Prim). Nesse mapa são 6 cabos, com custo total de **R$ 24**:

| Cabo | Custo |
|---|---|
| 3-4 (Jardim e Industrial) | R$ 2 |
| 1-2 (Centro e Vila Nova) | R$ 3 |
| 0-1 (Usina e Centro) | R$ 4 |
| 5-6 (Lago Azul e Alto da Serra) | R$ 4 |
| 2-4 (Vila Nova e Industrial) | R$ 5 |
| 4-6 (Industrial e Alto da Serra) | R$ 6 |

## Conceitos usados

- Grafo com custos nas arestas
- Busca em profundidade, para saber quais bairros estão com luz
- Algoritmo de Prim, para achar a solução mais barata

## Como compilar e rodar

Projeto em C feito no Code::Blocks.

1. Abra o arquivo `.cbp` do projeto no Code::Blocks
2. Compile e execute (F9)

Ou pelo terminal, com o GCC:

```bash
gcc *.c -o apagao
./apagao
```

## Autor

Felipe Gomes
[GitHub](https://github.com/Felipe-GGomes) | [LinkedIn](https://linkedin.com/in/felipe-gabriel-gomes)