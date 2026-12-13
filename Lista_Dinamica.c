#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#define TAM_MAX 50000

typedef struct no {
	int dado;
	struct no *proximo;
} No;

typedef struct lista {
	No *inicio;
} Lista;

Lista l;

void inserir(int numero, int posicao);
int remover(int posicao);
void imprimir();
void inicializar();
int verificarVazia();


void inicializar(){
	l.inicio = NULL;
}

int verificarVazia(){
	if(l.inicio == NULL){
		return 1;
	}else{
		return 0;
	}
}

void inserir(int numero, int posicao){
	No * Novonoh = (No *) malloc(sizeof(No));
	//alocar memoria para um novo noh da lista
	if(Novonoh != NULL){
	//se foi alocada memoria, adiciona o novoNo na lista
		Novonoh->dado = numero;
		//atribuir o elemento ao membro dado do novo noh
		Novonoh->proximo = NULL;
		//atribuir NULL ao campo proximo do novo noh
		if(verificarVazia()==1 || posicao==1){
			//verificar se a lista estah vazia ou se deseja inserir elemento na primeira posicao
			Novonoh->proximo = l.inicio;
			//o campo proximo do novo noh devera apontar para o noh apontado no inicio
			l.inicio = Novonoh;
			//atualiza o inicio da lista
		}else{
		//senao
			No * aux = NULL;
			//criar um ponteiro para no chamado auxiliar
			int posicaoNoAuxiliar =1 ;
			//criar uma variavel contador para saber qual a posicao do noh que auxiliar aponta e inicia com 1
			aux = l.inicio;
			//ponteiro auxiliar aponta para o primeiro noh da lista
			while(posicaoNoAuxiliar <  posicao-1 && aux->proximo != NULL ){
				aux = aux->proximo;
				posicaoNoAuxiliar++;
				//percorre a lista ateh encontrar o noh na posicao-1 ou o final da lista
			}
			Novonoh->proximo = aux->proximo;
			//atualiza o campo proximo do novoNoh
			aux->proximo = Novonoh;
			//atualiza o campo proximo do noh auxiliar
			}//senao informa o usuario que nao ha mais memoria
		}else{
		printf("\nNao ha mais memoria");
		//senao informa o usuario que nao ha mais memoria
		}



}

void imprimir() {
	if(!verificarVazia()){
	//verificar se a lista nao estah vazia
		No * aux = NULL;
		//Declara uma variavel ponteiro auxiliar para percorrer os nohs da lista
		aux = l.inicio;
		//comeca a percorrer a partir do inicio
		while(aux != NULL){
		//enquanto nao chegar no fim
			printf("\t%d", aux->dado);
			//imprimir o dado do noh apontado pelo ponteiro auxiliar
			aux = aux->proximo;
			//vai para o proximo noh
		}
	}else{
		printf("\nA lista estah vazia");
		//se estiver vazia, informa o usuario
	}
}

int remover(int posicao) {
	if(!verificarVazia()){
	//verifica se a lista nao estah vazia
		No * aux = NULL;
		//cria variavel auxiliar ponteiro para um noh
		int dado;
		//cria variavel para guardar o dado do noh a ser removido
		if(posicao ==1){
		//verificar se eh o primeiro elemento q sera removido
			aux = l.inicio;
			//variavel auxiliar aponta para o primeiro noh
			l.inicio = aux->proximo;
			//atualiza o inicio da lista
		}else{//senao
			No * NoAnterior = NULL;
			//declara uma variavel ponteiro noAnterior para percorrer os nohs da lista
			int posicaoNoAnterior =1;
			//criar uma variavel contador para saber qual a posicao do noh que anoAnterior aponta e inicia com 1
			NoAnterior = l.inicio;
			//ponteiro noAnterior aponta para o primeiro noh da lista
			while(posicaoNoAnterior < posicao-1 && NoAnterior !=NULL){
				//percorre a lista ateh encontra o noh de posicao anterior ao noh da posicao a remover ou final da lista
				NoAnterior = NoAnterior->proximo;
				posicaoNoAnterior++;
			}
			if(NoAnterior !=NULL && NoAnterior->proximo !=NULL){
			//se existir um noh na posicao desejada
				aux = NoAnterior->proximo;
				//ponteiro auxiliar aponta para o noh a ser removido
				NoAnterior->proximo = aux->proximo;
				//atualiza o membro proximo do noh anterior para apontar para o noh seguinte ao no apontado pelo ponteiro auxiliar
			}else{
				//se nao existe um noh na posicao desejada
				printf("\nNao existe elemento na posicao %d", posicao);
				//informa ao usuario que nao existe elemento na posicao indicada
				return 0;
			}
		}
		dado = aux->dado ;
		//atribuir o dado do noh a remover para a variavel dado	
		free(aux);
		//libera a memoria ocupada pelo noh removido
		return dado;
		//retorna o valor do noh removido
		}else{
			printf("\nA lista estah vazia");
		}//senao informa que a lista estah vazia
		return 0;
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
	return numeroAleatorio(0, quantidade-1) % quantidade + 1;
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
                imprimir();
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
