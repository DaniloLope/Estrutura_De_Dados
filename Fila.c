#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define TAM_MAX 50000

typedef struct fila {
	int vetor[TAM_MAX];
	int fim;
} Fila;

Fila f;

void inicializar();
int verificarVazia();
int verificarCheia();
void inserir(int numero);
void imprimir();
int remover();


void inicializar(){
	f.fim = -1;
}

int verificarVazia(){
	if(f.fim== -1){
		return 1;
	}else{
		return 0;
	}
}

int verificarCheia() {
	if(f.fim == TAM_MAX-1){
		return 1;
	}else{
		return 0;
	}
}

void inserir(int numero){
	if(verificarCheia() == 0 ){
		f.fim++;
		f.vetor[f.fim] = numero;
	}else{
		printf("A fila estah cheia");
	}
}

void imprimir(){
	if(verificarVazia() == 0){
		for(int i=0;i<=f.fim;i++){
			printf("%d\t",f.vetor[i]);
		}
	}else{
		printf("A fila estah vazia");
	}
}

int remover() {
	if(verificarVazia()==0){
		int aux, i;
		aux = f.vetor[0];
		for(i=0;i<f.fim;i++){
			f.vetor[i] = f.vetor[i+1];
		}
		f.fim--;
		return aux;
	}else{
		printf("A fila estah vazia");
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

	inicializar();

	do {
		//exibir o menu
		printf("\n    MENU");
		printf("\n1. Inserir %d elementos na fila", quantidade);
		printf("\n2. Remover %d elementos na fila", quantidade);
		printf("\n3. Imprimir a fila");
		printf("\n4. Inicializar a fila");
		printf("\n5. Sair");
		printf("\nDigite a opcao desejada: ");

		//ler a opcao desejada pelo usuario
		scanf("%d", &opcao);

		//processar a funcionalidade
		switch(opcao) {
			case 1:
				inicializar();
                start = (double) clock();
                for(i = 0; i < quantidade; i++){
                    temp = obterDado();
				    inserir(temp);
                    exibirDado(temp);
                }
                finish = (double) clock();
                elapsed = finish - start;
                printf("\nForam utilizados %.2f clocks", elapsed);
				break;
			case 2:
				inicializar();
                for(i = 0; i < quantidade; i++){
                    temp = obterDado();
				    inserir(temp);
                }
                start = (double) clock();
                for(i = 0; i < quantidade; i++){
				    temp = remover();
				    exibirDado(temp);
                }
                finish = (double) clock();
                elapsed = finish - start;
                printf("\nForam utilizados %.2f clocks", elapsed);
				break;
			case 3:
				inicializar();
                for(i = 0; i < quantidade; i++){
                    temp = obterDado();
				    inserir(temp);
                }
                start = (double) clock();
				imprimir();
                finish = (double) clock();
                elapsed = finish - start;
                printf("\nForam utilizados %.2f clocks", elapsed);
				break;
			case 4:
				inicializar();
				break;
			case 5:
				printf("Encerrando o programa...");
				break;
			default:
				printf("\nOpcao invalida. Escolha um numero valido de opcao.");
		}

	} while(opcao != 5);
}