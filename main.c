#include <stdio.h>
#include <stdlib.h>
#include "EstacaoEletrica.h"

int main(){
    int orcamento = 40, gasto = 0;
    int opcao, c, comLuz;

    Grafo *mapa = cria_Grafo(7, 10, 1);
    insereAresta(mapa, 0, 1, 0, 4);
    insereAresta(mapa, 0, 2, 0, 7);
    insereAresta(mapa, 1, 2, 0, 3);
    insereAresta(mapa, 1, 3, 0, 6);
    insereAresta(mapa, 1, 4, 0, 10);
    insereAresta(mapa, 2, 4, 0, 5);
    insereAresta(mapa, 3, 4, 0, 2);
    insereAresta(mapa, 3, 5, 0, 8);
    insereAresta(mapa, 4, 5, 0, 9);
    insereAresta(mapa, 4, 6, 0, 6);
    insereAresta(mapa, 5, 6, 0, 4);

    Grafo *rede = cria_Grafo(7, 10, 1);

    mostraComoJogar();

    do{
        printf("\n----------------- MENU -----------------\n");
        printf("Orcamento: R$ %d | Gasto: R$ %d\n", orcamento, gasto);
        printf("1 - Ver mapa\n");
        printf("2 - Construir cabo\n");
        printf("3 - Ver solucao mais barata\n");
        printf("4 - Como jogar\n");
        printf("5 - Sobre\n");
        printf("0 - Sair\n");
        printf("-----------------------------------------\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        while((c = getchar()) != '\n' && c != EOF);

        switch(opcao){
            case 1: verMapa(mapa, rede); break;
            case 2:
                construirCabo(mapa, rede, &orcamento, &gasto);
                comLuz = mostraEnergia(rede);
                if(comLuz == 7){
                    printf("\nPARABENS! Toda a cidade esta com energia!\n");
                    printf("Voce gastou R$ %d. O minimo possivel era R$ %.0f.\n", gasto, custoMinimo(mapa));
                    opcao = 0;
                } else {
                    if(!podeConstruir(mapa, rede, orcamento)){
                        printf("\nFIM DE JOGO! O dinheiro acabou e %d bairro(s) ficaram sem luz.\n", 7 - comLuz);
                        opcao = 0;
                    }
                }
                break;
            case 3: verSolucao(mapa); break;
            case 4: mostraComoJogar(); break;
            case 5: mostraSobre(); break;
            case 0: break;
            default: printf("Opcao invalida! Tente novamente.\n");
        }
    } while(opcao != 0);

    libera_Grafo(mapa);
    libera_Grafo(rede);
    return 0;
}
