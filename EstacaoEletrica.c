#include <stdio.h>
#include <stdlib.h>
#include "EstacaoEletrica.h"

struct grafo
{
    int eh_ponderado;
    int nro_vertices;
    int grau_max;
    int** arestas;
    float** pesos;
    int* grau;
};

Grafo* cria_Grafo(int nro_vertices, int grau_max, int eh_ponderado)
{
    Grafo *gr;
    gr = (Grafo*) malloc(sizeof(struct grafo));
    if(gr != NULL)
    {
        int i;
        gr->nro_vertices = nro_vertices;
        gr->grau_max = grau_max;
        gr->eh_ponderado = (eh_ponderado != 0)?1:0;
        gr->grau = (int*) calloc(nro_vertices,sizeof(int));

        gr->arestas = (int**) malloc(nro_vertices * sizeof(int*));
        for(i=0; i<nro_vertices; i++)
        {
            gr->arestas[i] = (int*) malloc(grau_max * sizeof(int));
        }

        if(gr->eh_ponderado)
        {
            gr->pesos = (float**) malloc(nro_vertices * sizeof(float*));
            for(i=0; i<nro_vertices; i++)
            {
                gr->pesos[i] = (float*) malloc(grau_max * sizeof(float));
            }
        }
    }
    return gr;
}

void libera_Grafo(Grafo* gr)
{
    if(gr != NULL)
    {
        int i;
        for(i=0; i<gr->nro_vertices; i++)
        {
            free(gr->arestas[i]);
        }
        free(gr->arestas);

        if(gr->eh_ponderado)
        {
            for(i=0; i<gr->nro_vertices; i++)
            {
                free(gr->pesos[i]);
            }
            free(gr->pesos);
        }
        free(gr->grau);
        free(gr);
    }
}

int insereAresta(Grafo* gr, int orig, int dest, int eh_digrafo, float peso)
{
    if(gr == NULL)
        return 0;
    if(orig < 0 || orig >= gr->nro_vertices)
    {
        return 0;
    }
    if(dest < 0 || dest >= gr->nro_vertices)
    {
        return 0;
    }

    gr->arestas[orig][gr->grau[orig]] = dest;
    if(gr->eh_ponderado)
    {
        gr->pesos[orig][gr->grau[orig]] = peso;
    }
    gr->grau[orig]++;

    if(eh_digrafo == 0)
    {
        insereAresta(gr,dest,orig,1,peso);
    }
    return 1;
}

int removeAresta(Grafo* gr, int orig, int dest, int eh_digrafo)
{
    if(gr == NULL)
    {
        return 0;
    }
    if(orig < 0 || orig >= gr->nro_vertices)
    {
        return 0;
    }
    if(dest < 0 || dest >= gr->nro_vertices)
    {
        return 0;
    }

    int i = 0;
    while(i<gr->grau[orig] && gr->arestas[orig][i] != dest)
    {
        i++;
    }
    if(i == gr->grau[orig])
    {
        return 0;
    }

    gr->grau[orig]--;
    gr->arestas[orig][i] = gr->arestas[orig][gr->grau[orig]];

    if(gr->eh_ponderado)
    {
        gr->pesos[orig][i] = gr->pesos[orig][gr->grau[orig]];
    }

    if(eh_digrafo == 0)
    {
        removeAresta(gr,dest,orig,1);
    }
    return 1;
}

void imprime_Grafo(Grafo *gr)
{
    if(gr == NULL)
    {
        return;
    }

    int i, j;
    for(i=0; i < gr->nro_vertices; i++)
    {
        printf(".Vertice %d, vinculado a: ", i);
        for(j=0; j < gr->grau[i]; j++)
        {
            if(gr->eh_ponderado)
            {
                printf("%d(Peso %.2f), ", gr->arestas[i][j], gr->pesos[i][j]);
            }
            else
            {
                printf("%d, ", gr->arestas[i][j]);
            }
        }
        printf("\n");
    }
}

int procuraMenorDistancia(float *dist, int *visitado, int NV)
{
    int i, menor = -1, primeiro = 1;
    for(i=0; i < NV; i++)
    {
        if(dist[i] >= 0 && visitado[i] == 0)
        {
            if(primeiro)
            {
                menor = i;
                primeiro = 0;
            }
            else
            {
                if(dist[menor] > dist[i])
                {
                    menor = i;
                }
            }
        }
    }
    return menor;
}

void menorCaminho_Grafo(Grafo *gr, int ini, int *ant, float *dist, int chave)
{
    int i, cont, NV, ind, *visitado, vert, encontrou = 0;
    cont = NV = gr->nro_vertices;
    visitado = (int*) malloc(NV * sizeof(int));
    for(i=0; i < NV; i++)
    {
        ant[i] = -1;
        dist[i] = -1;
        visitado[i] = 0;
    }

    dist[ini] = 0;
    while(cont > 0)
    {
        vert = procuraMenorDistancia(dist, visitado, NV);

        if(vert == -1)
            break;

        if (vert == chave)
        {
            printf("\nChave %d procurada, encontra-se no grafo\n", vert);
            encontrou = 1;
        }
        visitado[vert] = 1;
        cont--;
        for(i=0; i<gr->grau[vert]; i++)
        {
            ind = gr->arestas[vert][i];
            if(dist[ind] < 0)
            {
                dist[ind] = dist[vert] + 1;
                ant[ind] = vert;
            }
            else
            {
                if(dist[ind] > dist[vert] + 1)
                {
                    dist[ind] = dist[vert] + 1;
                    ant[ind] = vert;
                }
            }
        }
    }

    free(visitado);
    if (!encontrou)
    {
        printf("\nChave %d procurada, nao encontra-se no grafo!\n\n", chave);
    }
}

int buscaProfundidade(Grafo *gr, int ini, int *visitado, int cont, int chave, int encontrou)
{
    int i;
    visitado[ini] = cont;
    if (ini == chave)
    {
        printf("\nChave %d procurada, encontra-se no grafo\n", ini);
        encontrou = 1;
    }
    for(i=0; i<gr->grau[ini]; i++)
    {
        if(!visitado[gr->arestas[ini][i]])
            encontrou = buscaProfundidade(gr,gr->arestas[ini][i],visitado,cont+1, chave, encontrou);
    }

    return encontrou;
}
void buscaProfundidade_Grafo(Grafo *gr, int ini, int *visitado, int chave)
{
    int i, cont = 1, encontrou = 0;
    for(i=0; i<gr->nro_vertices; i++)
    {
        visitado[i] = 0;
    }
    encontrou = buscaProfundidade(gr,ini,visitado,cont, chave, 0);

    for(i=0; i < gr->nro_vertices; i++)
    {
        printf(". Vertice %d -> Visita na iteracao %d\n",i,visitado[i]);
    }

    if (!encontrou)
    {
        printf("\nChave %d procurada, nao encontra-se no grafo!\n", chave);
    }
}

void buscaLargura_Grafo(Grafo *gr, int ini, int *visitado, int chave)
{
    int i, vert, NV, cont = 1, encontrou = 0;
    int *fila, IF = 0, FF = 0;
    for(i=0; i<gr->nro_vertices; i++)
    {
        visitado[i] = 0;
    }

    NV = gr->nro_vertices;
    fila = (int*) malloc(NV * sizeof(int));
    FF++;
    fila[FF] = ini;

    visitado[ini] = cont;
    printf("\nFila: \n");
    printf(".[%d]=%d \t", FF, fila[FF]);
    while(IF != FF)
    {
        IF = (IF + 1) % NV;
        vert = fila[IF];
        if (vert == chave)
        {
            printf("\nChave %d procurada, encontra-se no grafo", vert);
            encontrou = 1;
        }
        cont++;
        printf("\n");
        for(i=0; i<gr->grau[vert]; i++)
        {
            if(!visitado[gr->arestas[vert][i]])
            {
                FF = (FF + 1) % NV;
                fila[FF] = gr->arestas[vert][i];
                visitado[gr->arestas[vert][i]] = cont;
            }
            printf(".[%d]=%d \t", FF, fila[FF]);
        }
    }

    printf("\n\n");
    free(fila);

    for(i=0; i < gr->nro_vertices; i++)
    {
        printf(". Vertice %d -> Visita na iteracao %d\n",i,visitado[i]);
    }

    if (!encontrou)
    {
        printf("\nChave %d procurada, nao encontra-se no grafo!\n", chave);
    }

}

char nomes[7][30] = {"Usina", "Centro", "Vila Nova", "Jardim",
                     "Industrial", "Lago Azul", "Alto da Serra"};

void imprimeMapa_Grafo(Grafo *gr, char nomes[][30])
{
    int i, j;
    if(gr == NULL)
        return;
    for(i = 0; i < gr->nro_vertices; i++){
        for(j = 0; j < gr->grau[i]; j++){
            if(i < gr->arestas[i][j])
                printf(" %s <--> %s : R$ %.0f\n", nomes[i], nomes[gr->arestas[i][j]], gr->pesos[i][j]);
        }
    }
}

float pesoAresta_Grafo(Grafo *gr, int orig, int dest)
{
    int j;
    if(gr == NULL)
        return -1;
    for(j = 0; j < gr->grau[orig]; j++){
        if(gr->arestas[orig][j] == dest){
            if(gr->eh_ponderado)
                return gr->pesos[orig][j];
            else
                return 1;
        }
    }
    return -1;
}

// Algoritmo de Prim baseado em: BACKES, Andre. Estrutura de Dados Descomplicada em Linguagem C. Rio de Janeiro: Elsevier, 2016.
void algoritmoPrim_Grafo(Grafo *gr, int orig, int *pai)
{
    int i, j, dest, primeiro, NV = gr->nro_vertices;
    float menorPeso;
    for(i = 0; i < NV; i++)
        pai[i] = -1;
    pai[orig] = orig;
    while(1){
        primeiro = 1;
        for(i = 0; i < NV; i++){
            if(pai[i] != -1){
                for(j = 0; j < gr->grau[i]; j++){
                    if(pai[gr->arestas[i][j]] == -1){
                        if(primeiro){
                            menorPeso = gr->pesos[i][j];
                            orig = i;
                            dest = gr->arestas[i][j];
                            primeiro = 0;
                        } else {
                            if(menorPeso > gr->pesos[i][j]){
                                menorPeso = gr->pesos[i][j];
                                orig = i;
                                dest = gr->arestas[i][j];
                            }
                        }
                    }
                }
            }
        }
        if(primeiro == 1)
            break;
        pai[dest] = orig;
    }
}

void mostraBairros(){
    int i;
    for(i = 0; i < 7; i++)
        printf("  %d - %s\n", i, nomes[i]);
}

void verMapa(Grafo *mapa, Grafo *rede){
    printf("\n--- Cabos possiveis ---\n");
    imprimeMapa_Grafo(mapa, nomes);
    printf("\n--- Cabos construidos ---\n");
    imprimeMapa_Grafo(rede, nomes);
}

void construirCabo(Grafo *mapa, Grafo *rede, int *orcamento, int *gasto){
    int orig, dest, c;
    float custo;

    printf("\n--- Construir cabo ---\n");
    mostraBairros();
    printf("Bairro de origem: ");
    scanf("%d", &orig);
    printf("Bairro de destino: ");
    scanf("%d", &dest);
    while((c = getchar()) != '\n' && c != EOF);

    if(orig < 0 || orig > 6 || dest < 0 || dest > 6){
        printf("Bairro invalido!\n");
        return;
    }

    custo = pesoAresta_Grafo(mapa, orig, dest);
    if(custo < 0){
        printf("Nao existe cabo entre %s e %s.\n", nomes[orig], nomes[dest]);
        return;
    }
    if(pesoAresta_Grafo(rede, orig, dest) >= 0){
        printf("Esse cabo ja foi construido!\n");
        return;
    }
    if(custo > *orcamento){
        printf("Dinheiro insuficiente! Esse cabo custa R$ %.0f.\n", custo);
        return;
    }

    insereAresta(rede, orig, dest, 0, custo);
    *orcamento -= custo;
    *gasto += custo;
    printf("Cabo %s <--> %s construido por R$ %.0f!\n", nomes[orig], nomes[dest], custo);
}

void verSolucao(Grafo *mapa){
    int pai[7], i;
    float total = 0;

    algoritmoPrim_Grafo(mapa, 0, pai);

    printf("\n--- Solucao mais barata ---\n");
    for(i = 1; i < 7; i++){
        printf("  %s <--> %s : R$ %.0f\n", nomes[pai[i]], nomes[i], pesoAresta_Grafo(mapa, pai[i], i));
        total += pesoAresta_Grafo(mapa, pai[i], i);
    }
    printf("Custo minimo: R$ %.0f\n", total);

    printf("\nPor que essa e a mais barata?\n");
    printf("O algoritmo de Prim comeca na Usina e, a cada passo,\n");
    printf("escolhe o cabo mais barato que leva energia para um\n");
    printf("bairro que ainda esta sem luz. Assim liga os 7 bairros\n");
    printf("com apenas 6 cabos, sem nenhum cabo sobrando.\n");

    printf("\nComo a luz funciona:\n");
    printf("A energia sai da Usina. Um bairro so tem luz se existir\n");
    printf("um caminho de cabos ate a Usina. Se voce ligar dois bairros\n");
    printf("apagados entre si, eles continuam sem luz. Quando um deles\n");
    printf("for ligado a um bairro com luz, os dois acendem juntos.\n");
}

int mostraEnergia(Grafo *rede){
    int visitado[7], i, comLuz = 0;
    for(i = 0; i < 7; i++)
        visitado[i] = 0;
    buscaProfundidade(rede, 0, visitado, 1, -1, 0);

    printf("\n--- Energia na cidade ---\n");
    for(i = 0; i < 7; i++){
        if(visitado[i]){
            printf("  [LUZ]     %s\n", nomes[i]);
            comLuz++;
        } else {
            printf("  [APAGADO] %s\n", nomes[i]);
        }
    }
    return comLuz;
}

float custoMinimo(Grafo *mapa){
    int pai[7], i;
    float total = 0;
    algoritmoPrim_Grafo(mapa, 0, pai);
    for(i = 1; i < 7; i++)
        total += pesoAresta_Grafo(mapa, pai[i], i);
    return total;
}

int podeConstruir(Grafo *mapa, Grafo *rede, int orcamento){
    int visitado[7], i, j, viz;
    for(i = 0; i < 7; i++)
        visitado[i] = 0;
    buscaProfundidade(rede, 0, visitado, 1, -1, 0);

    for(i = 0; i < mapa->nro_vertices; i++){
        for(j = 0; j < mapa->grau[i]; j++){
            viz = mapa->arestas[i][j];
            if(visitado[i] && !visitado[viz] && mapa->pesos[i][j] <= orcamento)
                return 1;
        }
    }
    return 0;
}

void mostraComoJogar(){
    printf("\n=========== COMO JOGAR ===========\n");
    printf("A cidade esta sem energia! Sua missao e levar luz\n");
    printf("da Usina ate todos os 7 bairros.\n\n");
    printf("- Voce tem R$ 40 para construir cabos.\n");
    printf("- Cada cabo liga dois bairros e tem um preco.\n");
    printf("- Um bairro so tem luz se estiver ligado na Usina,\n");
    printf("  direto ou passando por outros bairros.\n");
    printf("- Use a opcao 1 para ver os cabos e os precos.\n");
    printf("- Use a opcao 2 para construir um cabo.\n\n");
    printf("VITORIA: todos os bairros com luz.\n");
    printf("DERROTA: o dinheiro nao da para ligar mais ninguem.\n");
    printf("Tente gastar o minimo possivel!\n");
    printf("==================================\n");
}

void mostraSobre(){
    printf("\n============= SOBRE =============\n");
    printf("Apagao na Cidade\n");
    printf("Trabalho final de Estrutura de Dados 2 - UTFPR\n");
    printf("Aluno: Felipe Gabriel Gomes\n\n");
    printf("A cidade e um grafo: os bairros sao os vertices\n");
    printf("e os cabos sao as arestas, com o preco como peso.\n");
    printf("A busca em profundidade mostra quem tem luz e o\n");
    printf("algoritmo de Prim calcula a solucao mais barata.\n");
    printf("=================================\n");
}
