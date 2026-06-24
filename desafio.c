#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Definição da estrutura do contato
typedef struct {
    char nome[100];
    char telefone[20];
    char email[100];
} Contato;

// Protótipos das funções
int validar_email(char *email);
Contato* criar_contato();
void exibir_contato(Contato *c);
void listar_todos(Contato **lista, int total);
void buscar_contato(Contato **lista, int total);
int remover_contato(Contato **lista, int total);
void contar_contatos(int total);
void liberar_memoria(Contato **lista, int total);
void limpar_buffer();

int main() {
    Contato **agenda = NULL;
    int total_contatos = 0;
    int opcao;

    do {
        printf("\n--- GERENCIADOR DE CONTATOS ---\n");
        printf("1. Adicionar Contato\n");
        printf("2. Listar Todos os Contatos\n");
        printf("3. Buscar Contato pelo Nome\n");
        printf("4. Remover Contato\n");
        printf("5. Contar Total de Contatos\n");
        printf("6. Sair\n");
        printf("Escolha uma opcao: ");
        
        if (scanf("%d", &opcao) != 1) {
            printf("Opcao invalida!\n");
            limpar_buffer();
            continue;
        }
        limpar_buffer(); // Limpa o '\n' deixado pelo scanf

        switch (opcao) {
            case 1: {
                Contato *novo = criar_contato();
                if (novo != NULL) {
                    // Realoca a lista para caber mais um ponteiro de contato
                    agenda = (Contato **)realloc(agenda, (total_contatos + 1) * sizeof(Contato *));
                    agenda[total_contatos] = novo;
                    total_contatos++;
                    printf("Contato adicionado com sucesso!\n");
                }
                break;
            }
            case 2:
                listar_todos(agenda, total_contatos);
                break;
            case 3:
                buscar_contato(agenda, total_contatos);
                break;
            case 4:
                total_contatos = remover_contato(agenda, total_contatos);
                break;
            case 5:
                contar_contatos(total_contatos);
                break;
            case 6:
                printf("Encerrando o programa e liberando memoria...\n");
                liberar_memoria(agenda, total_contatos);
                agenda = NULL;
                break;
            default:
                printf("Opcao invalida! Tente novamente.\n");
        }
    } while (opcao != 6);

    return 0;
}

// Função auxiliar para limpar o buffer do teclado
void limpar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Valida se o email possui o caractere '@'
int validar_email(char *email) {
    if (strchr(email, '@') != NULL) {
        return 1; // Válido
    }
    return 0; // Inválido
}

// Cria um contato dinamicamente e retorna o ponteiro
Contato* criar_contato() {
    Contato *novo = (Contato *)malloc(sizeof(Contato));
    if (novo == NULL) {
        printf("Erro de alocacao de memoria!\n");
        return NULL;
    }

    printf("Digite o nome: ");
    fgets(novo->nome, sizeof(novo->nome), stdin);
    novo->nome[strcspn(novo->nome, "\n")] = '\0'; // Remove o '\n' do fgets

    printf("Digite o telefone: ");
    fgets(novo->telefone, sizeof(novo->telefone), stdin);
    novo->telefone[strcspn(novo->telefone, "\n")] = '\0';

    do {
        printf("Digite o e-mail: ");
        fgets(novo->email, sizeof(novo->email), stdin);
        novo->email[strcspn(novo->email, "\n")] = '\0';

        if (!validar_email(novo->email)) {
            printf("[ERRO] E-mail invalido! O e-mail deve conter '@'. Tente novamente.\n");
        }
    } while (!validar_email(novo->email));

    return novo;
}

// Exibe os dados de um único contato
void exibir_contato(Contato *c) {
    if (c != NULL) {
        printf("Nome: %s | Tel: %s | E-mail: %s\n", c->nome, c->telefone, c->email);
    }
}

// Lista todos os contatos da agenda
void listar_todos(Contato **lista, int total) {
    if (total == 0 || lista == NULL) {
        printf("A agenda esta vazia.\n");
        return;
    }
    printf("\n--- LISTA DE CONTATOS ---\n");
    for (int i = 0; i < total; i++) {
        printf("%d. ", i + 1);
        exibir_contato(lista[i]);
    }
}

// Busca contato por nome (sub-string parcial)
void buscar_contato(Contato **lista, int total) {
    if (total == 0 || lista == NULL) {
        printf("A agenda esta vazia.\n");
        return;
    }

    char termo[100];
    printf("Digite o nome (ou parte dele) para buscar: ");
    fgets(termo, sizeof(termo), stdin);
    termo[strcspn(termo, "\n")] = '\0';

    int encontrados = 0;
    printf("\n--- RESULTADOS DA BUSCA ---\n");
    for (int i = 0; i < total; i++) {
        // strstr procura uma string dentro de outra (case-sensitive aqui)
        if (strstr(lista[i]->nome, termo) != NULL) {
            exibir_contato(lista[i]);
            encontrados++;
        }
    }

    if (encontrados == 0) {
        printf("Nenhum contato encontrado com o termo '%s'.\n", termo);
    }
}

// Remove um contato e reorganiza a lista
int remover_contato(Contato **lista, int total) {
    if (total == 0 || lista == NULL) {
        printf("A agenda esta vazia. Nao ha o que remover.\n");
        return total;
    }

    char nome_remover[100];
    printf("Digite o nome exato do contato que deseja remover: ");
    fgets(nome_remover, sizeof(nome_remover), stdin);
    nome_remover[strcspn(nome_remover, "\n")] = '\0';

    int indice_encontrado = -1;
    for (int i = 0; i < total; i++) {
        if (strcmp(lista[i]->nome, nome_remover) == 0) {
            indice_encontrado = i;
            break;
        }
    }

    if (indice_encontrado == -1) {
        printf("Contato nao encontrado.\n");
        return total;
    }

    // Libera a memória do contato específico
    free(lista[indice_encontrado]);

    // Desloca os elementos subsequentes para preencher o buraco
    for (int i = indice_encontrado; i < total - 1; i++) {
        lista[i] = lista[i + 1];
    }

    printf("Contato removido com sucesso!\n");
    return total - 1; // Retorna o novo total de contatos
}

// Exibe a contagem atual de contatos
void contar_contatos(int total) {
    printf("Total de contatos cadastrados: %d\n", total);
}

// Libera toda a memória alocada dinamicamente
void liberar_memoria(Contato **lista, int total) {
    if (lista != NULL) {
        for (int i = 0; i < total; i++) {
            free(lista[i]); // Libera cada struct Contato
        }
        free(lista); // Libera o array de ponteiros
    }
    printf("Toda a memoria foi liberada com sucesso!\n");
}
