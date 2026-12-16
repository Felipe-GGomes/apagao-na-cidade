#ifndef ESTACAOELETRICA_H_INCLUDED
#define ESTACAOELETRICA_H_INCLUDED
typedef struct grafo Grafo;

Grafo* cria_Grafo(int nro_vertices, int grau_max, int eh_ponderado);
void libera_Grafo(Grafo* gr);
int insereAresta(Grafo* gr, int orig, int dest, int eh_digrafo, float peso);
int removeAresta(Grafo* gr, int orig, int dest, int eh_digrafo);
void buscaProfundidade_Grafo(Grafo *gr, int ini, int *visitado, int chave);
void buscaLargura_Grafo(Grafo *gr, int ini, int *visitado, int chave);
void menorCaminho_Grafo(Grafo *gr, int ini, int *antecessor, float *distancia, int chave);
void imprime_Grafo(Grafo *gr);
void imprimeMapa_Grafo(Grafo *gf, char nomes[][30]);
float pesoAresta_Grafo(Grafo *gr, int orig, int dest);
void algoritmoPrim_Grafo(Grafo *gr, int orig, int *pai);
void verMapa(Grafo *mapa, Grafo *rede);
void construirCabo(Grafo *mapa, Grafo *rede, int *orcamento, int *gasto);
void verSolucao(Grafo *mapa);
int mostraEnergia(Grafo *rede);
float custoMinimo(Grafo *mapa);
int podeConstruir(Grafo *mapa, Grafo *rede, int orcamento);
void mostraComoJogar();
void mostraSobre();
#endif // ESTACAOELETRICA_H_INCLUDED
