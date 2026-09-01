#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "pessoa.h"

// --- PROTÓTIPOS DAS FUNÇÕES (Declarações) ---

void limparPessoa(TPessoa p);
void lerTexto(char *buffer, int tamanho);
void apenasNumeros(const char *origem, char *destino);
void lerCPFValido(char *dest);
int cpfjaExiste(const TListaPessoas *lista, const char *cpf, int ignorarPosicao);
int adicionarHobbie(TPessoa *pessoa);

// mantém apenas os números
void apenasNumeros(const char *origem, char *destino) {
    int j = 0;
    for (int i = 0; origem[i] != '\0'; i++) { 
        if (isdigit(origem[i])) {
            destino[j++] = origem[i];
        }
    }
    destino[j] = '\0'; // Fecha a nova string
}

// Função para validar CPF )
int isCPF(const char *cpf) {
    // 1. Verifica se tem exatamente 11 digitos numericos
    if (strlen(cpf) != 11) return 0;

    for (int i = 0; i < 11; i++) {
        if (!isdigit(cpf[i])) return 0;
    }

    // 2. Rejeita CPFs com todos os digitos iguais (ex: 11111111111)
    int todosIguais = 1;
    for (int i = 1; i < 11; i++) {
        if (cpf[i] != cpf[0]) {
            todosIguais = 0;
            break;
        }
    }
    if (todosIguais) return 0;

    // 3. Valida o Primeiro Digito Verificador (DV1)
    int soma = 0;
    for (int i = 0; i < 9; i++) {
        soma += (cpf[i] - '0') * (10 - i);
    }
    int resto = (soma * 10) % 11;
    if (resto == 10) resto = 0;

    if (resto != (cpf[9] - '0')) return 0;

    // 4. Valida o Segundo Digito Verificador (DV2)
    soma = 0;
    for (int i = 0; i < 10; i++) {
        soma += (cpf[i] - '0') * (11 - i);
    }
    resto = (soma * 10) % 11;
    if (resto == 10) resto = 0;

    if (resto != (cpf[10] - '0')) return 0;

    return 1; // CPF Valido
}

// Função para validar CPF (simplificada, apenas verifica o tamanho)
void lerCPFValido(char *dest) {
    char entrada[20];
    char apenasDigitos[20];

    do {
        printf("Digite o CPF (com ou sem pontuacao): ");
        lerTexto(entrada, sizeof(entrada));

        // Limpa a string digitada e guarda só os números em 'apenasDigitos'
        apenasNumeros(entrada, apenasDigitos);

        if (!isCPF(apenasDigitos)) {
            printf("CPF invalido! Digite novamente.\n");
        }
    } while (!isCPF(apenasDigitos));

    // Copia os 11 números limpos + '\0' para a struct
    strcpy(dest, apenasDigitos);
}

// Função utilitária para leitura segura de strings
void lerTexto(char *buffer, int tamanho)
{
    if (fgets(buffer, tamanho, stdin) != NULL)
    {
        // Remove a quebra de linha '\n' se ela estiver presente
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}
// Lê os dados do teclado e retorna uma TPessoa preenchida
TPessoa lerPessoa()
{
    TPessoa p;
    char buffer[100];

    p.hobbies = NULL;
    p.qtdHobbies = 0;

    printf("Digite o nome: ");
    lerTexto(buffer, sizeof(buffer));

    // Aloca a memória exata para a string do nome
    p.nome = (char *)malloc((strlen(buffer) + 1) * sizeof(char));
    if (p.nome != NULL)
    {
        strcpy(p.nome, buffer);
    }
    // Leitura validada do CPF
    lerCPFValido(p.cpf);
    // Leitura validada da data de nascimento
    p.dtNasc = lerDataValida();

    while (1)
    {
        int resultado = adicionarHobbie(&p); // Adiciona hobbies à pessoa
        if (resultado == 0)
        {
            break; // Usuário digitou "fim", encerra a leitura de hobbies
        }
        else if (resultado == -1)
        {
            printf("Erro ao adicionar hobbie. Tente novamente.\n");
        }
    }

    return p;
}

// Libera a memória alocada dinamicamente para o nome
void limparPessoa(TPessoa p)
{
    if (p.nome != NULL)
    {
        free(p.nome);
    }

    for (int i = 0; i < p.qtdHobbies; i++)
    {
        free(p.hobbies[i]); // Libera cada string de hobbie
    }

    free(p.hobbies); // Libera o vetor de ponteiros de hobbies

    p.hobbies = NULL; // Evita dangling pointer
    p.qtdHobbies = 0; // Reseta a quantidade de hobbies
}

// --- GERENCIAMENTO DA LISTA ---

// Inicializa a lista em estado seguro (vazia)
void inicializarLista(TListaPessoas *lista)
{
    lista->item = NULL;
    lista->qtd = 0;
}

// Adiciona uma nova pessoa realocando o vetor de itens
int adicionarPessoa(TListaPessoas *lista, TPessoa novaPessoa)
{
    //Verifica se o CPF já existe na lista antes de adicionar

        if (cpfjaExiste(lista, novaPessoa.cpf, -1))
        {
            printf("CPF ja cadastrado! Pessoa nao adicionada.\n");
            limparPessoa(novaPessoa);
            return 0;

            // Aqui, o -1 indica que não há posição a ser ignorada, ou seja, estamos verificando toda a lista.
        }

    int novaQtd = lista->qtd + 1;

    TPessoa *temp = (TPessoa *)realloc(lista->item, novaQtd * sizeof(TPessoa));

    if (temp == NULL)
    {
        printf("Erro ao realocar memoria para a lista.\n");
        return 0;
    }

    lista->item = temp;
    lista->item[lista->qtd] = novaPessoa; // Copia a struct para a nova posição
    lista->qtd = novaQtd;                 // Atualiza o contador de cadastros

    return 1;
}
// Exibe todas as pessoas cadastradas
// const garante que a função não altere a lista original
void listarPessoas(const TListaPessoas *lista) {
    printf("\n=== LISTA DE PESSOAS (%d) ===\n", lista->qtd);

    for (int i = 0; i < lista->qtd; i++) {
        TPessoa p = lista->item[i]; // Copia para uma variável local de nome curto (facilita a leitura)
        char *c = p.cpf;

        // 1. Imprime o número e o nome
        printf("%d. %s | ", i + 1, p.nome);

        // 2. Imprime o CPF formatado (000.000.000-00)
        printf("CPF: %.3s.%.3s.%.3s-%.2s | ", c, c + 3, c + 6, c + 9);

        // 3. Imprime a data de nascimento e PULA A LINHA (\n)
        printf("%02d/%02d/%d\n", p.dtNasc.dia, p.dtNasc.mes, p.dtNasc.ano);

        // 4. Imprime os hobbies, se houver
        printf("   Hobbies: ");
        if (p.qtdHobbies == 0) {
            printf("Nenhum\n");
        } else {
            for (int j = 0; j < p.qtdHobbies; j++) {
                printf("%s", p.hobbies[j]);
                if (j < p.qtdHobbies - 1) {
                    printf(", ");
                }
            }
            printf("\n");
        }
    }
}

// Função para buscar uma pessoa pelo CPF

int buscarPorCPF(const TListaPessoas *Lista, const char *cpf){

    for(int i = 0; i < Lista->qtd; i++){
        if(strcmp(Lista->item[i].cpf, cpf) == 0){
            return i; // Retorna a posição da pessoa encontrada
        }
    }
    return -1; // Retorna -1 se não encontrar a pessoa
}

// Função para verificar se um CPF já existe na lista, ignorando uma posição específica (útil para edição)

int cpfjaExiste(const TListaPessoas *lista, const char *cpf, int ignorarPosicao) {
    
    for (int i = 0; i < lista->qtd; i++) { // Itera sobre cada pessoa na lista
        
        if (i != ignorarPosicao && strcmp(lista->item[i].cpf, cpf) == 0) { // Compara o CPF da pessoa na posição i com o CPF fornecido, ignorando a posição especificada
            return 1; // CPF já existe na lista
        }
    }
    return 0; // CPF não encontrado na lista
}


//função para excluir uma pessoa da lista

void excluirPessoa(TListaPessoas *lista){
    
    if(lista->qtd == 0){
        printf("Não há pessoas cadastradas na lista.\n");
        return;
    }

    char cpf[12]; // Buffer para armazenar o CPF digitado pelo usuário

    printf("Digite o CPF da pessoa que deseja excluir: ");
    lerCPFValido(cpf);

    int posicao = buscarPorCPF(lista, cpf); // Busca a posição da pessoa pelo CPF

    if(posicao == -1){

        printf("Pessoa nao encontrada na lista.\n");
        return;
    }

    limparPessoa(lista->item[posicao]); // Libera a memória do nome da pessoa a ser excluída

    for(int i = posicao; i < lista->qtd - 1; i++){ // Desloca os elementos para preencher o espaço vazio
        lista->item[i] = lista->item[i + 1]; // Desloca os elementos para preencher o espaço vazio
    }
    
    lista->qtd--; // Decrementa a quantidade de pessoas na lista

    if(lista -> qtd == 0){ // Se a lista ficar vazia, libera a memória do vetor e define o ponteiro como NULL

        free(lista->item);
        lista->item = NULL;
    }
    else{

        TPessoa *temp = realloc(lista->item, lista->qtd * sizeof(TPessoa)); // Realoca a memória para o tamanho correto da lista

        if(temp != NULL){ // Se a realocação for bem-sucedida, atualiza o ponteiro da lista
            lista->item = temp;
        }
        else{
            printf("Erro ao realocar memoria para a lista.\n");
        }
    }

    printf("Pessoa excluida com sucesso!\n");
}

// Função para editar uma pessoa da lista

void editarPessoa(TListaPessoas *lista){

    if(lista -> qtd == 0){
        printf("Não há pessoas cadastradas na lista.\n");
        return;
    }

    char cpf[12]; // Buffer para armazenar o CPF digitado pelo usuário

    printf("Digite o CPF da pessoa que deseja editar: ");
    lerCPFValido(cpf);

    int posicao = buscarPorCPF(lista, cpf); // Busca a posição da pessoa pelo CPF

    if(posicao == -1){

        printf("Pessoa nao encontrada na lista!\n");
        return;
    }

    printf("\n--- Editando Pessoa ---\n");

    TPessoa novaPessoa; // Cria uma nova estrutura TPessoa para armazenar os dados atualizados
    novaPessoa.hobbies = NULL; // Inicializa o ponteiro de hobbies como NULL
    novaPessoa.qtdHobbies = 0; // Inicializa a quantidade de hobbies como 0

    char buffer[100]; // Buffer temporário para armazenar o nome digitado pelo usuário

    printf("Digite o novo nome: ");
    lerTexto(buffer, sizeof(buffer)); // Lê o nome digitado pelo usuário e armazena no buffer

    novaPessoa.nome = malloc((strlen(buffer) + 1) * sizeof(char)); // Aloca memória para o novo nome

    if(novaPessoa.nome == NULL){ // Verifica se a alocação de memória foi bem-sucedida
        printf("Erro ao alocar memoria para o nome.\n");
        return;
    }

    strcpy(novaPessoa.nome, buffer); // Copia o nome do buffer para a nova estrutura TPessoa

    //leitura do novo CPF

    do{
        lerCPFValido(novaPessoa.cpf); // Lê o novo CPF digitado pelo usuário

        if(cpfjaExiste(lista, novaPessoa.cpf, posicao)){ // Verifica se o novo CPF já existe na lista, ignorando a posição atual
            
            printf("CPF ja cadastrado! Digite outro.\n");
        }
        else{
            break; // Sai do loop se o CPF for válido e não estiver duplicado
        }
    } while(1); // Loop infinito até que um CPF válido e não duplicado seja fornecido

    //leitura da nova data de nascimento-

    novaPessoa.dtNasc = lerDataValida(); // Lê a nova data de nascimento digitada pelo usuário

    limparPessoa(lista->item[posicao]); // Libera a memória do nome antigo da pessoa a ser editada
    lista->item[posicao] = novaPessoa; // Atualiza a pessoa na lista com os novos dados

    do{
        int resultado = adicionarHobbie(&lista->item[posicao]); // Adiciona hobbies à pessoa editada

        if(resultado == 0){ // Se o usuário digitar "fim", encerra a adição de hobbies
            break;
        }
        else if(resultado == -1){ // Se houver erro na alocação de memória, exibe uma mensagem de erro
            printf("Erro ao adicionar hobbie. Tente novamente.\n");
        }
    } while(1); // Loop infinito até que o usuário decida encerrar a adição de hobbies

    printf("Pessoa editada com sucesso!\n");
}

int adicionarHobbie(TPessoa *pessoa){
    char buffer[100];

    printf("Digite o hobbie(ou fim para terminar): ");
    lerTexto(buffer, sizeof(buffer));

    if(strcmp(buffer, "fim") == 0){
        return 0; // Retorna 0 para indicar que o usuário deseja terminar a entrada de hobbies
    }

    char **temp = realloc(pessoa -> hobbies, (pessoa -> qtdHobbies + 1) * sizeof(char*));

    if(temp == NULL){
        printf("Erro ao alocar memoria para hobbies.\n");
        return -1; // Retorna -1 para indicar erro na alocação de memória
    }

    pessoa -> hobbies = temp; // Atualiza o ponteiro de hobbies da pessoa com o novo ponteiro realocado
    
    pessoa -> hobbies[pessoa -> qtdHobbies] = malloc((strlen(buffer) + 1) * sizeof(char));

    if(pessoa -> hobbies[pessoa -> qtdHobbies] == NULL){
        printf("Erro ao alocar memoria para o hobbie.\n");
        return -1; // Retorna -1 para indicar erro na alocação de memória
    }

    strcpy(pessoa -> hobbies[pessoa -> qtdHobbies], buffer); // Copia o hobbie digitado para a nova posição alocada
    pessoa -> qtdHobbies++; // Incrementa a quantidade de hobbies da pessoa
    return 1; // Retorna 1 para indicar sucesso na adição do hobbie

}

// função para salvar arquivo em texto

void salvarArquivo(const TListaPessoas *lista){
    
    FILE *arquivo = fopen("pessoas.txt", "w");

    if(arquivo == NULL){

        printf("Erro ao abrir o arquivo.\n");
        return;
    }

    for(int i = 0; i < lista -> qtd; i++){

        TPessoa p = lista -> item[i];

        fprintf(arquivo, "%s\n", p.nome);
        fprintf(arquivo, "%s\n", p.cpf);
        fprintf(arquivo, "%02d/%02d/%04d\n", p.dtNasc.dia, p.dtNasc.mes, p.dtNasc.ano);
        
        fprintf(arquivo, "%d\n", p.qtdHobbies);

        for(int j = 0; j < p.qtdHobbies; j++){

            fprintf(arquivo, "%s\n", p.hobbies[j]);
        }
    }

    fclose(arquivo);

    printf("Arquivo salvo com sucesso!\n");
}

//função para carregar arquivo em texto

void carregarArquivo(TListaPessoas *lista)
{
    FILE *arquivo = fopen("pessoas.txt", "r");

    if (arquivo == NULL)
    {
        // Se o arquivo ainda não existir, não há nada para carregar
        return;
    }

    char buffer[100];

    // Lê o nome de cada pessoa.
    // O loop termina quando não houver mais linhas no arquivo.
    while (fgets(buffer, sizeof(buffer), arquivo) != NULL)
    {
        TPessoa p;

        // Inicializa a pessoa
        p.nome = NULL;
        p.hobbies = NULL;
        p.qtdHobbies = 0;

        // Remove o '\n' do final do nome
        buffer[strcspn(buffer, "\n")] = '\0';

        // Aloca memória para o nome
        p.nome = malloc((strlen(buffer) + 1) * sizeof(char));

        if (p.nome == NULL)
        {
            printf("Erro ao alocar memoria para o nome.\n");
            fclose(arquivo);
            return;
        }

        // Copia o nome para a memória alocada
        strcpy(p.nome, buffer);

        //LER CPF

        if (fgets(p.cpf, sizeof(p.cpf), arquivo) == NULL)
        {
            limparPessoa(p);
            break;
        }

        p.cpf[strcspn(p.cpf, "\n")] = '\0';


        // LER DT DE NASCIMENTO

        if (fgets(buffer, sizeof(buffer), arquivo) == NULL)
        {
            limparPessoa(p);
            break;
        }

        sscanf(buffer, "%d/%d/%d",
               &p.dtNasc.dia,
               &p.dtNasc.mes,
               &p.dtNasc.ano);


        // LER QTD DE HOBBIES

        if (fgets(buffer, sizeof(buffer), arquivo) == NULL)
        {
            limparPessoa(p);
            break;
        }

        int qtdHobbies;

        if (sscanf(buffer, "%d", &qtdHobbies) != 1)
        {
            limparPessoa(p);
            break;
        }


        //LER HOBBIES

        for (int j = 0; j < qtdHobbies; j++)
        {
            if (fgets(buffer, sizeof(buffer), arquivo) == NULL)
            {
                limparPessoa(p);
                fclose(arquivo);
                return;
            }

            buffer[strcspn(buffer, "\n")] = '\0';

            // Aumenta o vetor de hobbies
            char **temp = realloc(
                p.hobbies,
                (p.qtdHobbies + 1) * sizeof(char *)
            );

            if (temp == NULL)
            {
                printf("Erro ao alocar memoria para hobbies.\n");
                limparPessoa(p);
                fclose(arquivo);
                return;
            }

            p.hobbies = temp;

            // Aloca memória para o novo hobby
            p.hobbies[p.qtdHobbies] =
                malloc((strlen(buffer) + 1) * sizeof(char));

            if (p.hobbies[p.qtdHobbies] == NULL)
            {
                printf("Erro ao alocar memoria para o hobbie.\n");
                limparPessoa(p);
                fclose(arquivo);
                return;
            }

            // Copia o hobby
            strcpy(p.hobbies[p.qtdHobbies], buffer);

            p.qtdHobbies++;
        }

        adicionarPessoa(lista, p);
    }

    fclose(arquivo);
}


// Libera a memória de cada nome e do vetor principal de itens
void destruirLista(TListaPessoas *lista)
{
    for (int i = 0; i < lista->qtd; i++)
    {
        limparPessoa(lista->item[i]);
    }
    free(lista->item);
    lista->item = NULL;
    lista->qtd = 0;
}