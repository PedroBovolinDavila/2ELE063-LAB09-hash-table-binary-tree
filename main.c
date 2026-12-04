#if 0
#include "stdio.h"
#include "stdlib.h"

#define TAM 7

typedef struct NoHash {
	int chave;
	double valor;
	struct NoHash* prox;
} NoHash;

typedef struct {
	NoHash* baldes[TAM];
	int quantidade;
} TabelaHash;

void inicializar_hash_table(TabelaHash* tabela);
int hash(const int chave);
NoHash* buscar_hash(TabelaHash* tabela, int chave, int* inspecoes);
int inserir_hash(TabelaHash* tabela, int chave, double valor);
int remover_hash(TabelaHash* tabela, int chave);
void destruir(TabelaHash* tabela);

int main() {
	TabelaHash hash_table;

	inicializar_hash_table(&hash_table);

	inserir_hash(&hash_table, 10, 1.5);
	inserir_hash(&hash_table, 17, 2.5);
	inserir_hash(&hash_table, 24, 3.5);
	inserir_hash(&hash_table, 5, 4.5);
	inserir_hash(&hash_table, 8, 5.5);

	printf("Quantidade atual: %d\n\n", hash_table.quantidade);

	int insp;
	NoHash* aux;

	printf("Buscando chave 17...\n");

	aux = buscar_hash(&hash_table, 17, &insp);

	if (aux != NULL)
		printf("Chave: %d | Valor: %.2lf | Inspecoes: %d\n\n",
			aux->chave, aux->valor, insp);
	else
		printf("Chave nao encontrada | Inspecoes: %d\n\n", insp);

	printf("Buscando chave 99...\n");

	aux = buscar_hash(&hash_table, 99, &insp);

	if (aux != NULL)
		printf("Chave: %d | Valor: %.2lf | Inspecoes: %d\n\n",
			aux->chave, aux->valor, insp);
	else
		printf("Chave nao encontrada | Inspecoes: %d\n\n", insp);

	printf("Atualizando chave 17...\n");

	inserir_hash(&hash_table, 17, 9.5);

	aux = buscar_hash(&hash_table, 17, &insp);

	if (aux != NULL)
		printf("Chave: %d | Valor: %.2lf | Inspecoes: %d\n\n",
			aux->chave, aux->valor, insp);

	printf("Quantidade final: %d\n", hash_table.quantidade);

	return 0;
}

void inicializar_hash_table(TabelaHash* tabela) {
	if (tabela == NULL) return;

	tabela->quantidade = 0;
	
	for (int i = 0; i < TAM; i++)
		tabela->baldes[i] = NULL;
}

int hash(const int chave) {
	return chave % TAM;
}

NoHash* buscar_hash(TabelaHash* tabela, int chave, int* inspecoes) {
	if (tabela == NULL || inspecoes == NULL || chave < 0) return NULL;
	*inspecoes = 0;

	NoHash* aux = tabela->baldes[hash(chave)];

	while (aux != NULL) {
		(*inspecoes)++;
		if (aux->chave == chave) return aux;
		aux = aux->prox;
	}

	return NULL;
}

int inserir_hash(TabelaHash* tabela, int chave, double valor) {
	if (tabela == NULL || chave < 0) return 0;

	int insp;
	NoHash* hash_node_existente = buscar_hash(tabela, chave, &insp);

	if (hash_node_existente != NULL) {
		hash_node_existente->valor = valor;
		return 1;
	}

	NoHash* hash_node = malloc(sizeof(*hash_node));
	if (hash_node == NULL) return 0;

	hash_node->valor = valor;
	hash_node->chave = chave;

	int index = hash(chave);

	hash_node->prox = tabela->baldes[index];
	tabela->baldes[index] = hash_node;
	(tabela->quantidade)++;

	return 1;
}

int remover_hash(TabelaHash* tabela, int chave) {
	if (tabela == NULL || chave < 0) return 0;

	int insp;
	NoHash* hash_node_procurado = buscar_hash(tabela, chave, &insp);

	if (hash_node_procurado == NULL) return 0;

	int index = hash(chave);
	if (hash_node_procurado == tabela->baldes[index]) {
		tabela->baldes[index] = hash_node_procurado->prox;
		free(hash_node_procurado);
		tabela->quantidade--;
		return 1;
	}

	NoHash* aux = tabela->baldes[index];
	while (aux->prox != hash_node_procurado)
		aux = aux->prox;

	aux->prox = hash_node_procurado->prox;
	free(hash_node_procurado);
	tabela->quantidade--;
	return 1;
}

void destruir(TabelaHash* tabela) {
	if (tabela == NULL) return;

	for (int i = 0; i < TAM; i++) {
		NoHash* aux = tabela->baldes[i];

		while (aux != NULL) {
			NoHash* next = aux->prox;
			free(aux);
			aux = next;
		}

		tabela->baldes[i] = NULL;
	}

	free(tabela);
	tabela = NULL;
}

#endif

#if 1
#include "stdio.h"
#include "stdlib.h"

typedef struct NoArvore {
	int chave;
	struct NoArvore* esq, * dir;
} NoArvore;

NoArvore* criar_no(int chave);
int inserir_abb(NoArvore** raiz, int chave);
NoArvore* buscar_no(NoArvore* raiz, int chave);
void em_ordem(const NoArvore* raiz);
void liberar_abb(NoArvore* raiz);

int main() {
	NoArvore* abb = NULL;

	inserir_abb(&abb, 40);
	inserir_abb(&abb, 20);
	inserir_abb(&abb, 60);
	inserir_abb(&abb, 10);
	inserir_abb(&abb, 30);
	inserir_abb(&abb, 40);
	inserir_abb(&abb, 70);
	inserir_abb(&abb, 25);
	inserir_abb(&abb, 35);

	em_ordem(abb);

	

	return 0;
}

NoArvore* criar_no(int chave) {
	NoArvore* node = malloc(sizeof(*node));
	if (node == NULL) return NULL;

	node->chave = chave;
	node->dir = node->esq = NULL;
	return node;
}

int inserir_abb(NoArvore** raiz, int chave) {
	if (raiz == NULL) return -1;

	NoArvore* pai = NULL;
	NoArvore* atual = *raiz;

	while (atual != NULL) {
		pai = atual;
		if (atual->chave == chave) return 0;
		if (chave < atual->chave)
			atual = atual->esq;
		else
			atual = atual->dir;
	}

	NoArvore* node = criar_no(chave);
	if (node == NULL) return -1;

	if (pai == NULL) *raiz = node;
	else if (pai->chave > chave) pai->esq = node;
	else pai->dir = node;

	return 1;
}

NoArvore* buscar_no(NoArvore* raiz, int chave) {
	if (raiz == NULL) return NULL;

	NoArvore* aux = raiz;
	
	while (aux != NULL) {
		if (aux->chave == chave) return aux;
		if (chave > aux->chave) aux = aux->dir;
		if (chave < aux->chave) aux = aux->esq;
	}

	return NULL;
}

void em_ordem(const NoArvore* raiz) {
	if (raiz == NULL) return;

	em_ordem(raiz->dir);
	printf("%d, ", raiz->chave);
	em_ordem(raiz->esq);
}

void liberar_abb(NoArvore* raiz) {
	if (raiz == NULL) return;

	liberar_abb(raiz->esq);
	liberar_abb(raiz->dir);
	free(raiz);
}

#endif
