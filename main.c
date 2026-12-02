#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARQUIVO "veiculos.dat"

typedef struct {
    int ano;
    char cor[30];
    int quilometragem;
} Especificacoes;

typedef struct {
    char nome[60];
    char telefone[20];
} Proprietario;

typedef struct {
    int codigo;
    char marca[30];
    char modelo[40];
    char placa[12];
    float preco;
    char situacao[20];
    Especificacoes especificacoes;
    Proprietario proprietario;
} Veiculo;

void limparEntrada(void);
void lerTexto(const char *mensagem, char *texto, int tamanho);
int lerInteiro(const char *mensagem);
float lerPreco(void);
void lerDados(Veiculo *veiculo);
void mostrarVeiculo(const Veiculo *veiculo);
void cadastrar(void);
void consultar(void);
void atualizar(void);
void excluir(void);
void listar(void);

int main(void) {
    int opcao;

    do {
        printf("\n======================================\n");
        printf("       CONCESSIONARIA - VEICULOS\n");
        printf("======================================\n");
        printf(" 1 - Cadastrar veiculo\n");
        printf(" 2 - Consultar veiculo\n");
        printf(" 3 - Atualizar veiculo\n");
        printf(" 4 - Excluir veiculo\n");
        printf(" 5 - Listar veiculos\n");
        printf(" 0 - Sair\n");
        printf("--------------------------------------\n");
        opcao = lerInteiro("Escolha: ");

        switch (opcao) {
            case 1: cadastrar(); break;
            case 2: consultar(); break;
            case 3: atualizar(); break;
            case 4: excluir(); break;
            case 5: listar(); break;
            case 0: puts("Programa encerrado."); break;
            default: puts("Opcao invalida.");
        }
    } while (opcao != 0);

    return 0;
}

void limparEntrada(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

void lerTexto(const char *mensagem, char *texto, int tamanho) {
    printf("%s", mensagem);
    if (fgets(texto, tamanho, stdin)) {
        texto[strcspn(texto, "\n")] = '\0';
    }
}

int lerInteiro(const char *mensagem) {
    int valor;
    printf("%s", mensagem);
    while (scanf("%d", &valor) != 1) {
        limparEntrada();
        printf("Digite um numero valido: ");
    }
    limparEntrada();
    return valor;
}

float lerPreco(void) {
    float preco;
    printf("Preco (R$): ");
    while (scanf("%f", &preco) != 1 || preco < 0) {
        limparEntrada();
        printf("Digite um preco valido: R$ ");
    }
    limparEntrada();
    return preco;
}

void lerDados(Veiculo *v) {
    lerTexto("Marca: ", v->marca, sizeof(v->marca));
    lerTexto("Modelo: ", v->modelo, sizeof(v->modelo));
    lerTexto("Placa: ", v->placa, sizeof(v->placa));
    v->especificacoes.ano = lerInteiro("Ano: ");
    lerTexto("Cor: ", v->especificacoes.cor, sizeof(v->especificacoes.cor));
    v->especificacoes.quilometragem = lerInteiro("Quilometragem: ");
    v->preco = lerPreco();
    lerTexto("Situacao (Disponivel/Vendido): ", v->situacao, sizeof(v->situacao));
    lerTexto("Nome do proprietario: ", v->proprietario.nome, sizeof(v->proprietario.nome));
    lerTexto("Telefone do proprietario: ", v->proprietario.telefone, sizeof(v->proprietario.telefone));
}

void mostrarVeiculo(const Veiculo *v) {
    printf("\n+--------------------------------------\n");
    printf("| Veiculo #%d: %s %s\n", v->codigo, v->marca, v->modelo);
    printf("| Placa: %-12s Ano: %d\n", v->placa, v->especificacoes.ano);
    printf("| Cor: %-15s Km: %d\n", v->especificacoes.cor, v->especificacoes.quilometragem);
    printf("| Preco: R$ %.2f  Situacao: %s\n", v->preco, v->situacao);
    printf("| Proprietario: %s (%s)\n",
           v->proprietario.nome[0] ? v->proprietario.nome : "Nao informado",
           v->proprietario.telefone[0] ? v->proprietario.telefone : "sem telefone");
    printf("+--------------------------------------\n");
}

void cadastrar(void) {
    FILE *arq;
    Veiculo v;
    int codigo;

    puts("\n--- CADASTRO ---");
    codigo = lerInteiro("Codigo: ");
    if (codigo <= 0) { puts("O codigo deve ser positivo."); return; }

    arq = fopen(ARQUIVO, "rb");
    if (arq) {
        while (fread(&v, sizeof(v), 1, arq) == 1) {
            if (v.codigo == codigo) {
                fclose(arq);
                puts("Ja existe um veiculo com esse codigo.");
                return;
            }
        }
        fclose(arq);
    }
    v.codigo = codigo;
    lerDados(&v);
    arq = fopen(ARQUIVO, "ab");
    if (!arq) { puts("Erro ao abrir arquivo."); return; }
    fwrite(&v, sizeof(v), 1, arq);
    fclose(arq);
    puts("Veiculo cadastrado com sucesso.");
}

void consultar(void) {
    FILE *arq = fopen(ARQUIVO, "rb");
    Veiculo v;
    int codigo = lerInteiro("Codigo para consulta: "), achou = 0;

    if (!arq) { puts("Nenhum veiculo cadastrado."); return; }
    while (fread(&v, sizeof(v), 1, arq) == 1) {
        if (v.codigo == codigo) { mostrarVeiculo(&v); achou = 1; break; }
    }
    fclose(arq);
    if (!achou) puts("Veiculo nao encontrado.");
}

void atualizar(void) {
    FILE *arq = fopen(ARQUIVO, "rb+");
    Veiculo v;
    int codigo = lerInteiro("Codigo para atualizar: "), achou = 0;

    if (!arq) { puts("Nenhum veiculo cadastrado."); return; }
    while (fread(&v, sizeof(v), 1, arq) == 1) {
        if (v.codigo == codigo) {
            puts("Digite os novos dados:");
            lerDados(&v);
            fseek(arq, -(long)sizeof(v), SEEK_CUR);
            fwrite(&v, sizeof(v), 1, arq);
            achou = 1;
            break;
        }
    }
    fclose(arq);
    puts(achou ? "Veiculo atualizado." : "Veiculo nao encontrado.");
}

void excluir(void) {
    FILE *arq = fopen(ARQUIVO, "rb");
    FILE *temp;
    Veiculo v;
    int codigo = lerInteiro("Codigo para excluir: "), achou = 0;

    if (!arq) { puts("Nenhum veiculo cadastrado."); return; }
    temp = fopen("temporario.dat", "wb");
    if (!temp) { fclose(arq); puts("Erro ao criar arquivo temporario."); return; }
    while (fread(&v, sizeof(v), 1, arq) == 1) {
        if (v.codigo == codigo) achou = 1;
        else fwrite(&v, sizeof(v), 1, temp);
    }
    fclose(arq);
    fclose(temp);
    if (remove(ARQUIVO) != 0 || rename("temporario.dat", ARQUIVO) != 0)
        puts("Erro ao atualizar os dados.");
    else
        puts(achou ? "Veiculo excluido." : "Veiculo nao encontrado.");
}

void listar(void) {
    FILE *arq = fopen(ARQUIVO, "rb");
    Veiculo v;
    int quantidade = 0;

    if (!arq) { puts("Nenhum veiculo cadastrado."); return; }
    puts("\n========== VEICULOS CADASTRADOS ==========");
    while (fread(&v, sizeof(v), 1, arq) == 1) {
        mostrarVeiculo(&v);
        quantidade++;
    }
    fclose(arq);
    if (!quantidade) puts("Nenhum veiculo cadastrado.");
}
