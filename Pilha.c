
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>
#define TAM_MAX 50000

typedef struct _pilha {
    int vetor[TAM_MAX];
    int topo;
} Pilha;

Pilha p;

void inicializarPilha();
void push(int dado);
void imprimir();
int pop();
int verificarVazia();
int verificarCheia();

void inicializarPilha() {
    p.topo = -1;
}

int verificarVazia() {
    if(p.topo == -1)
        return 1;
    else return 0;
}

int verificarCheia() {
    if(p.topo == TAM_MAX-1)
        return 1;
    else return 0;
}

void push(int dado){
    //verificar se a pilha nao estah cheia
    if(!verificarCheia()) {
        //atualiza o topo da pilha
        p.topo++;
        //insere o elemento no vetor na posição topo
        p.vetor[p.topo] = dado;
    } else {
        //se estiver cheia, informa o usuário
        printf("\nA pilha estah cheia");
    }
}

void imprimir() {
    //verificar se a pilha nao esta vazia
    if(!verificarVazia()) {
        //define uma variavel auxiliar
        int aux;
        //percorre o vetor do topo ate a base
        for(aux = p.topo; aux >= 0; aux--)
            //imprimir o elemento na posicao
            printf("\n%d", p.vetor[aux]);
    } else {
        //se estiver vazia, informa o usuario
        printf("\nA pilha estah vazia");
    }
}

int pop() {
    //verificar se a pilha não está vazia
    if(!verificarVazia()) {
        //define variável aux
        int aux;
        //aux irá guardar o elemento do topo da pilha
        aux = p.vetor[p.topo];
        //atualiza o topo da pilha
        p.topo--;
        //retorna número removido
        return aux;
    } else {
        //se estiver vazia, informa o usuário
        printf("\nA pilha estah vazia");
        return 0;
    }
}

int numeroAleatorio(int low, int high) {
    int k;
    double d;
    d = (double) rand() / ((double) TAM_MAX + 1);
    k = d * (high - low + 1);
    return low + k;
}

int obterDado() {
    return numeroAleatorio(0, TAM_MAX);
}

void exibirDado(int p) {
    printf("\nElemento: %i", p);
}

double start, finish, elapsed;

int main(int argc, char *argv[]) {
    int temp, opcao, quantidade, i;

    printf("\nDigite a quantidade de elementos para testar: ");
    scanf("%d", &quantidade);

    inicializarPilha();

    do {
        //exibir o menu
        printf("\n    MENU");
        printf("\n1. Inserir %d elementos na pilha", quantidade);
        printf("\n2. Remover %d elementos na pilha", quantidade);
        printf("\n3. Imprimir a pilha");
        printf("\n4. Inicializar a pilha");
        printf("\n5. Sair");
        printf("\nDigite a opcao desejada: ");

        //ler a opcao desejada pelo usuario
        scanf("%d", &opcao);

        //processar a funcionalidade
        switch(opcao) {
            case 1:
                inicializarPilha();
                start = (double) clock();
                for(i = 0; i < quantidade; i++){
                    temp = obterDado();
                    push(temp);
                    exibirDado(temp);
                }
                finish = (double) clock();
                elapsed = finish - start;
                printf("\nForam utilizados %.2f clocks", elapsed);
                break;

            case 2:
                inicializarPilha();
                for(i = 0; i < quantidade; i++){
                    temp = obterDado();
                    push(temp);
                }
                start = (double) clock();
                for(i = 0; i < quantidade; i++){
                    temp = pop();
					exibirDado(temp);
                }
                finish = (double) clock();
                elapsed = finish - start;
                printf("\nForam utilizados %.2f clocks", elapsed);
                break;

            case 3:
                inicializarPilha();
                for(i = 0; i < quantidade; i++){
                    temp = obterDado();
                    push(temp);
                }
                start = (double) clock();
                imprimir();
                finish = (double) clock();
                elapsed = finish - start;
                printf("\nForam utilizados %.2f clocks", elapsed);
                break;

            case 4:
                inicializarPilha();
                break;

            case 5:
                printf("\nEncerrando o programa...");
                break;

            default:
                printf("\nOpcao invalida. Escolha um numero valido de opcao.");
        }

    } while(opcao != 5);
}
