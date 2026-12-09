#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#define TAM_MAX 50000

typedef struct _no{
    int dado;
    struct _no *proximo;
}No;

typedef struct _fila{
    No *inicio;
    No *final;
}Fila;

Fila f;

void inicializar();
int verificarVazia();
void inserir(int numero);
void imprimir();
int remover();

void inicializar() {
	f.inicio=NULL;
	f.final=NULL;
}

int verificarVazia() {
	if(f.inicio==NULL){
		return 1;
	}else{
		return 0;
	}
}

void inserir(int dado) {
	No * Novonoh = (No *) malloc(sizeof(No));
    //aloca memoria para um novo noh da fila
	if(Novonoh != NULL){
		//se foi alocado memoria, adiciona o novoNo no fim da fila
        Novonoh->dado = dado;
		//guarda o numero a inserir na fila na variavel dado do novoNo
		Novonoh->proximo = NULL;
        //o novoNo sera o ultimo elemento da fila, logo nao tem próximo
		if(verificarVazia()==1){
			f.inicio = Novonoh;
	    	//se a fila estiver vazia, o novoNo sera tambem o inicio da fila		
		}else{
			f.final->proximo = Novonoh ;
        	//se ja tiver elementos na fila, adiciona o novoNo apos o noh que estah no final da fila
		}
		f.final = Novonoh;
        //atualiza o final da fila para que seja o novoNo
    }else{
	printf("Nao ha mais memoria");
	//senao informa o usuario que nao ha mais memoria
	}

}

void imprimir() {
	if(!verificarVazia()){
    //verificar se a fila nao estah vazia
		No * aux ;
	    //Declara uma variavel ponteiro auxiliar para percorrer os nohs da fila
        aux = f.inicio;
		//comeca a percorre a fila do inicio
		while (aux != NULL)		{
		//enquanto nao chegar no fim
			printf("\t%d", aux->dado);
 	        //imprimir o dado do noh apontado por aux
			aux = aux->proximo;
	        //vai para o proximo noh
		}	
    }else{
	printf("\nA fila estah vazia");
	//se estiver vazia, informa o usuario
	}
}

int remover() {
	if(!verificarVazia()){
    //verificar se a fila nao estah vazia
		No * aux;
        //cria variavel que vai apontar para o noh a ser removido
		int dado;
        //cria variavel para guardar o dado do noh a ser removido
		aux = f.inicio;
        //aux aponta para o noh do inicio da fila
		dado = f.inicio->dado; /*OUU 		dado = aux->dado;*/
        //dado ira guardar o elemento do inicio da fila
		f.inicio = aux->proximo;
        //atualizar o inicio da fila
			if(f.inicio==NULL)
			f.final=NULL;
        //se o noh removido for o no final da fila, atualiza o final da fila
        free(aux);
		//libera a memoria ocupada pelo noh removido
		return dado;
        //retorna o valor do noh removido
    }else{
	printf("\nA fila estah vazia");
	return 0;
	//se a fila estiver vazia, informa o usuario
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

