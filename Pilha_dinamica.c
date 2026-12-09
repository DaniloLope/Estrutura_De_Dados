#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#define TAM_MAX 50000

typedef struct _no {
    int dado;
    struct _no *anterior;
} No;

typedef struct _pilha {
    No *topo;
} Pilha;

Pilha p;

void inicializar();
int verificarVazia();
void push(int dado);
void imprimir();
int pop();

void inicializar() {
	p.topo = NULL;
}

int verificarVazia() {
	if(p.topo==NULL){
		return 1;
	}else{
		return 0;
	}
}

void push(int dado) {
	No * Novonoh = (No *) malloc(sizeof(No));
	if(Novonoh != NULL){
		Novonoh->dado = dado;
		Novonoh->anterior = p.topo;
		p.topo = Novonoh;
	}else{
		printf("A pilha estah cheia pois nao ha mais memoria disponivel");
	}
   
}

void imprimir() {
	if(!verificarVazia()){
		No * aux; 
		aux = p.topo;
		while(aux != NULL){
			printf("\n%d", aux->dado);
			aux = aux->anterior;
		}
		/*OUUU

		for(aux = p.topo; aux != NULL; aux = aux->anterior){
   		 printf("\n%d", aux->dado);
		}*/
	}else{
		printf("A pilha estah vazia");
	}

}

int pop () {
	if (verificarVazia()==0){
		No * aux;
		int dado;
		aux = p.topo;
		dado = p.topo->dado;
		p.topo = aux->anterior;
		free(aux);
		return dado;
	}else{
		printf("A pilha estah vazia");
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
		printf("\n1. Inserir %d elementos na pilha", quantidade);
		printf("\n2. Remover %d elementos na pilha", quantidade);;
		printf("\n3. Imprimir a pilha");
		printf("\n4. Inicializar a pilha");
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
                    push(temp);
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
                inicializar();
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

