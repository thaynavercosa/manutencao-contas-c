#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int conta;
    char nome[50];
    float saldo;
    int ativo;
} Cliente;

void cadastrar(FILE *arq) {
    Cliente c;
    int pos;

    printf("Posicao do registro: ");
    scanf("%d", &pos);

    printf("Numero da conta: ");
    scanf("%d", &c.conta);

    printf("Nome: ");
    fgets(c.nome, 50, stdin);

    printf("Saldo: ");
    scanf("%f", &c.saldo);

    c.ativo = 1;

    fseek(arq, pos * sizeof(Cliente), SEEK_SET);
    fwrite(&c, sizeof(Cliente), 1, arq);

    printf("Cliente cadastrado com sucesso!\n");
}

void consultar(FILE *arq) {
    Cliente c;
    int conta, achou = 0;

    printf("Numero da conta: ");
    scanf("%d", &conta);

    rewind(arq);

    while (fread(&c, sizeof(Cliente), 1, arq) == 1) {
        if (c.conta == conta && c.ativo == 1) {
            printf("\nConta: %d\n", c.conta);
            printf("Nome: %s\n", c.nome);
            printf("Saldo: %.2f\n", c.saldo);
            achou = 1;
            break;
        }
    }

    if (!achou) {
        printf("Conta nao encontrada.\n");
    }
}

void atualizar(FILE *arq) {
    Cliente c;
    int conta, achou = 0;

    printf("Numero da conta: ");
    scanf("%d", &conta);

    rewind(arq);

    while (fread(&c, sizeof(Cliente), 1, arq) == 1) {
        if (c.conta == conta && c.ativo == 1) {
            printf("Novo saldo: ");
            scanf("%f", &c.saldo);

            fseek(arq, -sizeof(Cliente), SEEK_CUR);
            fwrite(&c, sizeof(Cliente), 1, arq);

            printf("Saldo atualizado com sucesso!\n");
            achou = 1;
            break;
        }
    }

    if (!achou) {
        printf("Conta nao encontrada.\n");
    }
}

void encerrarConta(FILE *arq) {
    Cliente c;
    int conta, achou = 0;

    printf("Numero da conta: ");
    scanf("%d", &conta);

    rewind(arq);

    while (fread(&c, sizeof(Cliente), 1, arq) == 1) {
        if (c.conta == conta && c.ativo == 1) {
            c.ativo = 0;

            fseek(arq, -sizeof(Cliente), SEEK_CUR);
            fwrite(&c, sizeof(Cliente), 1, arq);

            printf("Conta encerrada com sucesso!\n");
            achou = 1;
            break;
        }
    }

    if (!achou) {
        printf("Conta nao encontrada.\n");
    }
}

void listar(FILE *arq) {
    Cliente c;

    while (fread(&c, sizeof(Cliente), 1, arq) == 1) {
        if (c.ativo == 1) {
            printf("\nConta: %d\n", c.conta);
            printf("Nome: %s\n", c.nome);
            printf("Saldo: %.2f\n", c.saldo);
        }
    }
}

int main() {
    FILE *arq;
    int op;

    arq = fopen("clientes.dat", "r+b");

    if (arq == NULL) {
        arq = fopen("clientes.dat", "w+b");
    }

    do {
        printf("\n=== MENU ===\n");
        printf("1 - Cadastrar cliente\n");
        printf("2 - Consultar cliente\n");
        printf("3 - Atualizar saldo\n");
        printf("4 - Encerrar conta\n");
        printf("5 - Listar clientes\n");
        printf("6 - Restaurar leitura do inicio\n");
        printf("7 - Encerrar programa\n");
        printf("Opcao: ");
        scanf("%d", &op);

        switch (op) {
            case 1:
                cadastrar(arq);
                break;

            case 2:
                consultar(arq);
                break;

            case 3:
                atualizar(arq);
                break;

            case 4:
                encerrarConta(arq);
                break;

            case 5:
                rewind(arq);
                listar(arq);
                break;

            case 6:
                rewind(arq);
                printf("Leitura reposicionada no inicio do arquivo.\n");
                break;

            case 7:
                printf("Programa encerrado.\n");
                break;

            default:
                printf("Opcao invalida.\n");
        }

    } while (op != 7);

    fclose(arq);

    return 0;
}