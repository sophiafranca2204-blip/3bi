#ifndef PESSOA_H
#define PESSOA_H

#include "data_utils.h" // Precisa do TData

typedef struct {
    char *nome;
    char cpf[12];
    TData dtNasc;

    char **hobbies;
    int qtdHobbies;
} TPessoa;

typedef struct {
    TPessoa *item;
    int qtd;
} TListaPessoas;

// Operações da Lista
void inicializarLista(TListaPessoas *lista);
int adicionarPessoa(TListaPessoas *lista, TPessoa novaPessoa);
void listarPessoas(const TListaPessoas *lista);
int buscarPorCPF(const TListaPessoas *lista, const char *cpf);
int cpfjaExiste(const TListaPessoas *lista, const char *cpf, int ignorarPosicao);
void excluirPessoa(TListaPessoas *Lista);
void editarPessoa(TListaPessoas *lista);
void destruirLista(TListaPessoas *lista);

//Arquivos        
void salvarArquivo(const TListaPessoas *lista);
void carregarArquivo (TListaPessoas *lista);

// Funções de Leitura
TPessoa lerPessoa(void);
int isCPF(const char *cpf);

#endif // PESSOA_H