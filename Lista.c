#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define TAM_MAX 50000

typedef struct _Lista {
    int vetor[TAM_MAX];
    int fim;
} Lista;

Lista l;

void inicializar();
int verificarVazia();
int verificarCheia();
void inserir(int numero, int posicao);
void imprimir();
int remover(int posicao);


void inicializar() {
	l.fim=-1;
}

int verificarVazia() {
	if(l.fim==-1){
		return 1;
	}else{
		return 0;
	}
}

int verificarCheia() {
	if(l.fim == TAM_MAX-1){
		return 1;
	}else{
		return 0;
	}
}

void inserir(int dado, int posicao) {
	if(!verificarCheia()){
		if(posicao>l.fim){
			l.fim++;
			l.vetor[l.fim] = dado;
		}else{
			for(int i=l.fim;i>=posicao;i--){
				l.vetor[i+1] = l.vetor[i];
			}
			l.vetor[posicao] = dado;
			l.fim++;
		}
	}else{
		printf("A lista estah cheia");
	}

}

void imprimir() {
	if(verificarVazia()==0){
		for(int i=0;i<=l.fim;i++){
			printf("%d ", l.vetor[i]);
		}
	}else{
		printf("A lista estah vazia!");
	}
}

int remover(int posicao)  {
	if(verificarVazia()==0){
		if(posicao<=l.fim){
			int aux;
			aux = l.vetor[posicao];
			for(int i=posicao;i<l.fim;i++){
				l.vetor[i] = l.vetor[i+1];
			}
			l.fim--;
			return aux;
		}else{
			printf("Nao existe elemento na posicao");
			return 0;
		}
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

int obterPosicao(int quantidade) {
	return numeroAleatorio(0, quantidade-1);
}

double start, finish, elapsed;

int main(int argc, char *argv[]) {
	int temp, opcao, quantidade, i, posicao;
	printf("\nDigite a quantidade de elementos para testar: ");
	scanf("%d", &quantidade);

	inicializar();

	do {
		//exibir o menu
		printf("\n    MENU");
		printf("\n1. Inserir %d elementos na Lista", quantidade);
		printf("\n2. Remover  %d elementos na Lista", quantidade);
		printf("\n3. Imprimir a Lista");
		printf("\n4. Inicializar a Lista");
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
					posicao = obterPosicao(quantidade);
					inserir(temp, posicao);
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
					posicao = obterPosicao(quantidade);
					inserir(temp, posicao);
				}
				start = (double) clock();
				for(i = 0; i < quantidade; i++){
    				posicao = obterPosicao(quantidade - i);
					temp = remover(posicao);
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
					posicao = obterPosicao(quantidade);
					inserir(temp, posicao);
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
