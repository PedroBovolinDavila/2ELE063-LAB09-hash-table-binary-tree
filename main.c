#if 1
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

int main() {
	TabelaHash hash_table;

	inicializar_hash_table(&hash_table);

	int insp;
	buscar_hash(&hash_table, 17, &insp);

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

	NoHash* aux = tabela->baldes[index];

	hash_node->prox = aux;
	tabela->baldes[index] = hash_node;
	(tabela->quantidade)++;

	return 1;
}

#endif
