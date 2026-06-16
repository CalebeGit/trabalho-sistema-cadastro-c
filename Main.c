#include <stdio.h>
#include <string.h>

#define MAX 10

struct Aluno {
    int id;
    char nome[50];
    float nota;
};

int main() {
    struct Aluno alunos[MAX];
    int totalRegistros = 0;
    int opcao;

    do {
        printf("\n===== MENU PRINCIPAL =====\n");
        printf("1. Cadastrar registro\n");
        printf("2. Listar registros\n");
        printf("3. Buscar registro por ID\n");
        printf("4. Atualizar registro\n");
        printf("5. Remover registro\n");
        printf("0. Sair\n");
        printf("Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {
            printf("Entrada invalida. Digite um numero.\n");
            // limpa o buffer de entrada em caso de erro
            while (getchar() != '\n');
            continue;
        }

        if (opcao == 1) {
            /* ----- CADASTRAR ----- */
            if (totalRegistros >= MAX) {
                printf("Erro: nao ha espaco disponivel. Vetor cheio (%d/%d).\n", totalRegistros, MAX);
            } else {
                int novoId;
                printf("Digite o ID do aluno: ");
                scanf("%d", &novoId);

                // validação: ID duplicado
                int duplicado = 0;
                int i;
                for (i = 0; i < totalRegistros; i++) {
                    if (alunos[i].id == novoId) {
                        duplicado = 1;
                        break;
                    }
                }

                if (duplicado) {
                    printf("Erro: ja existe um registro com o ID %d.\n", novoId);
                } else if (novoId < 0) {
                    printf("Erro: o ID nao pode ser negativo.\n");
                } else {
                    char novoNome[50];
                    float novaNota;

                    printf("Digite o nome do aluno: ");
                    scanf(" %49[^\n]", novoNome);

                    printf("Digite a nota do aluno: ");
                    scanf("%f", &novaNota);

                    if (novaNota < 0 || novaNota > 10) {
                        printf("Erro: nota invalida. Deve estar entre 0 e 10.\n");
                    } else {
                        alunos[totalRegistros].id = novoId;
                        strcpy(alunos[totalRegistros].nome, novoNome);
                        alunos[totalRegistros].nota = novaNota;
                        totalRegistros++;
                        printf("Registro cadastrado com sucesso! Total: %d/%d\n", totalRegistros, MAX);
                    }
                }
            }

        } else if (opcao == 2) {
            /* ----- LISTAR ----- */
            if (totalRegistros == 0) {
                printf("Nenhum registro cadastrado.\n");
            } else {
                int i;
                printf("\n--- LISTA DE REGISTROS (%d) ---\n", totalRegistros);
                printf("%-6s %-30s %-6s\n", "ID", "Nome", "Nota");
                for (i = 0; i < totalRegistros; i++) {
                    printf("%-6d %-30s %-6.2f\n", alunos[i].id, alunos[i].nome, alunos[i].nota);
                }
            }

        } else if (opcao == 3) {
            /* ----- BUSCAR ----- */
            if (totalRegistros == 0) {
                printf("Nenhum registro cadastrado.\n");
            } else {
                int idBusca, encontrado = 0, i;
                printf("Digite o ID a buscar: ");
                scanf("%d", &idBusca);

                for (i = 0; i < totalRegistros; i++) {
                    if (alunos[i].id == idBusca) {
                        printf("Registro encontrado:\n");
                        printf("ID: %d | Nome: %s | Nota: %.2f\n", alunos[i].id, alunos[i].nome, alunos[i].nota);
                        encontrado = 1;
                        break;
                    }
                }

                if (!encontrado) {
                    printf("Erro: nenhum registro encontrado com o ID %d.\n", idBusca);
                }
            }

        } else if (opcao == 4) {
            /* ----- ATUALIZAR ----- */
            if (totalRegistros == 0) {
                printf("Nenhum registro cadastrado.\n");
            } else {
                int idAtualizar, encontrado = 0, i, posicao = -1;
                printf("Digite o ID do registro a atualizar: ");
                scanf("%d", &idAtualizar);

                for (i = 0; i < totalRegistros; i++) {
                    if (alunos[i].id == idAtualizar) {
                        encontrado = 1;
                        posicao = i;
                        break;
                    }
                }

                if (!encontrado) {
                    printf("Erro: nenhum registro encontrado com o ID %d.\n", idAtualizar);
                } else {
                    char novoNome[50];
                    float novaNota;

                    printf("Novo nome: ");
                    scanf(" %49[^\n]", novoNome);
                    printf("Nova nota: ");
                    scanf("%f", &novaNota);

                    if (novaNota < 0 || novaNota > 10) {
                        printf("Erro: nota invalida. Atualizacao cancelada.\n");
                    } else {
                        strcpy(alunos[posicao].nome, novoNome);
                        alunos[posicao].nota = novaNota;
                        printf("Registro atualizado com sucesso!\n");
                    }
                }
            }

        } else if (opcao == 5) {
            /* ----- REMOVER ----- */
            if (totalRegistros == 0) {
                printf("Nenhum registro cadastrado.\n");
            } else {
                int idRemover, encontrado = 0, i, posicao = -1;
                printf("Digite o ID do registro a remover: ");
                scanf("%d", &idRemover);

                for (i = 0; i < totalRegistros; i++) {
                    if (alunos[i].id == idRemover) {
                        encontrado = 1;
                        posicao = i;
                        break;
                    }
                }

                if (!encontrado) {
                    printf("Erro: nenhum registro encontrado com o ID %d.\n", idRemover);
                } else {
                    // desloca os elementos seguintes para preencher o espaco vazio
                    for (i = posicao; i < totalRegistros - 1; i++) {
                        alunos[i] = alunos[i + 1];
                    }
                    totalRegistros--;
                    printf("Registro removido com sucesso! Total: %d/%d\n", totalRegistros, MAX);
                }
            }

        } else if (opcao == 0) {
            printf("Encerrando o programa...\n");

        } else {
            printf("Opcao invalida. Escolha uma opcao do menu.\n");
        }

    } while (opcao != 0);

    return 0;
}