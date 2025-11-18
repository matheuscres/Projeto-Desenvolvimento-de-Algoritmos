#include <stdio.h> 
#include <stdlib.h>
#include <string.h>

/* (função para remover espaços e quebras de linha) */
void aparar(char *s) {
    int len = strlen(s);
    while (len > 0 && (s[len-1] == '\n' || s[len-1] == '\r' || s[len-1] == ' ' || s[len-1] == '\t')) {
        s[--len] = '\0';
    }
    int inicio = 0;
    while (s[inicio] == ' ' || s[inicio] == '\t') inicio++;
    if (inicio > 0) memmove(s, s + inicio, strlen(s + inicio) + 1);
}

/* (função para ler linha) */
void lerLinha(char *buf, int tamanho) {
    if (fgets(buf, tamanho, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    aparar(buf);
}

/* (validar e-mail) */
int validarEmail(char email[]) {
    return (strchr(email, '@') && strchr(email, '.'));
}

/* (validar senha) */
int validarSenha(char senha[]) {
    return (strlen(senha) >= 7);
}

/* (estrutura de produto) */
typedef struct {
    char id[64];
    char nome[128];
    float preco;
} Produto;

/* (carregar produto por id - formato: id;nome;preco) */
int carregarProduto(char *id, Produto *produto) {
    FILE *arquivo = fopen("produtos.txt", "r");
    if (!arquivo) return 0;
    char linha[512];
    while (fgets(linha, sizeof(linha), arquivo)) {
        aparar(linha);
        if (linha[0] == '\0') continue;
        char *token;
        char idTok[128], nomeTok[256], precoTok[64];
        token = strtok(linha, ";");
        if (!token) continue;
        strncpy(idTok, token, sizeof(idTok)); idTok[sizeof(idTok)-1] = '\0'; aparar(idTok);
        token = strtok(NULL, ";");
        if (!token) continue;
        strncpy(nomeTok, token, sizeof(nomeTok)); nomeTok[sizeof(nomeTok)-1] = '\0'; aparar(nomeTok);
        token = strtok(NULL, ";");
        if (!token) continue;
        strncpy(precoTok, token, sizeof(precoTok)); precoTok[sizeof(precoTok)-1] = '\0'; aparar(precoTok);
        if (strcmp(idTok, id) == 0) {
            strncpy(produto->id, idTok, sizeof(produto->id)); produto->id[sizeof(produto->id)-1] = '\0';
            strncpy(produto->nome, nomeTok, sizeof(produto->nome)); produto->nome[sizeof(produto->nome)-1] = '\0';
            produto->preco = (float) atof(precoTok);
            fclose(arquivo);
            return 1;
        }
    }
    fclose(arquivo);
    return 0;
}

/* (listar produtos) */
void listarProdutos() {
    FILE *arquivo = fopen("produtos.txt", "r");
    if (!arquivo) {
        return;
    }
    char linha[512];
    int any = 0;
    printf("\n=== LISTA DE PRODUTOS ===\n");
    while (fgets(linha, sizeof(linha), arquivo)) {
        aparar(linha);
        if (linha[0] == '\0') continue;
        char *token;
        char idTok[128], nomeTok[256], precoTok[64];
        token = strtok(linha, ";");
        if (!token) continue;
        strncpy(idTok, token, sizeof(idTok)); idTok[sizeof(idTok)-1] = '\0'; aparar(idTok);
        token = strtok(NULL, ";");
        if (!token) continue;
        strncpy(nomeTok, token, sizeof(nomeTok)); nomeTok[sizeof(nomeTok)-1] = '\0'; aparar(nomeTok);
        token = strtok(NULL, ";");
        if (!token) continue;
        strncpy(precoTok, token, sizeof(precoTok)); precoTok[sizeof(precoTok)-1] = '\0'; aparar(precoTok);
        float preco = (float) atof(precoTok);
        printf("ID: %s | Nome: %s | Preco: R$ %.2f\n", idTok, nomeTok, preco);
        any = 1;
    }
    fclose(arquivo);
    if (!any) printf("Nenhum produto listado. Verifique o conteudo de produtos.txt\n");
}

/* (gerar novo id de pedido) */
int gerarNovoIdPedido() {
    FILE *arquivo = fopen("pedidos.txt", "r");
    if (!arquivo) return 1;
    char linha[256];
    int ultimo = 0;
    while (fgets(linha, sizeof(linha), arquivo)) {
        aparar(linha);
        if (linha[0] == '\0') continue;
        int idTemp;
        if (sscanf(linha, "%d;", &idTemp) == 1) {
            if (idTemp > ultimo) ultimo = idTemp;
        }
    }
    fclose(arquivo);
    return ultimo + 1;
}

/* (cadastrar pedido) */
void cadastrarPedido(char *emailUsuario) {
    listarProdutos();
    int idPedido = gerarNovoIdPedido();

    FILE *arquivoPedidos = fopen("pedidos.txt", "a");
    if (!arquivoPedidos) { return; }
    fprintf(arquivoPedidos, "%d;%s;-\n", idPedido, emailUsuario);
    fclose(arquivoPedidos);

    FILE *arquivoItens = fopen("itens_pedidos.txt", "a");
    if (!arquivoItens) { return; }

    printf("\nCriando pedido ID %d\n", idPedido);
    while (1) {
        char idProduto[64];
        char qtdStr[32];
        int quantidade;

        printf("Digite ID do produto (0 para finalizar): ");
        lerLinha(idProduto, sizeof(idProduto));
        if (strcmp(idProduto, "0") == 0) break;

        Produto produto;
        if (!carregarProduto(idProduto, &produto)) {
            printf("Produto nao encontrado.\n");
            continue;
        }

        printf("Quantidade: ");
        lerLinha(qtdStr, sizeof(qtdStr));
        quantidade = atoi(qtdStr);
        if (quantidade <= 0) { printf("Quantidade invalida.\n"); continue; }

        fprintf(arquivoItens, "ID_PEDIDO: %d | ID_PRODUTO: %s | QUANTIDADE: %d\n",
                idPedido, idProduto, quantidade);
        printf("Produto %s (x%d) adicionado.\n", produto.nome, quantidade);
    }

    fclose(arquivoItens);
    printf("Pedido %d criado com sucesso.\n", idPedido);
}

/* (listar pedidos do usuario) */
void listarPedidos(char *emailUsuario) {
    FILE *arquivoPedidos = fopen("pedidos.txt", "r");
    FILE *arquivoItens = fopen("itens_pedidos.txt", "r");
    if (!arquivoPedidos) {
        if (arquivoItens) fclose(arquivoItens);
        return;
    }
    char linha[512];
    int encontrou = 0;
    printf("\n=== MEUS PEDIDOS ===\n");
    while (fgets(linha, sizeof(linha), arquivoPedidos)) {
        aparar(linha);
        if (linha[0] == '\0') continue;
        char *token = strtok(linha, ";");
        if (!token) continue;
        int idPedido = atoi(token);
        token = strtok(NULL, ";");
        if (!token) continue;
        char emailArquivo[128]; strncpy(emailArquivo, token, sizeof(emailArquivo)); emailArquivo[sizeof(emailArquivo)-1] = '\0'; aparar(emailArquivo);
        token = strtok(NULL, ";");
        if (!token) continue;
        char nota[64]; strncpy(nota, token, sizeof(nota)); nota[sizeof(nota)-1] = '\0'; aparar(nota);
        if (strcmp(emailArquivo, emailUsuario) == 0) {
            encontrou = 1;
            printf("\nPedido %d | Nota: %s\n", idPedido, strcmp(nota, "-") == 0 ? "Sem avaliacao" : nota);
            printf("Itens:\n");
            if (arquivoItens) {
                rewind(arquivoItens);
                char linha2[512];
                int any = 0;
                while (fgets(linha2, sizeof(linha2), arquivoItens)) {
                    int idLinha; char idProdArquivo[128]; int quantidade;
                    if (sscanf(linha2, "ID_PEDIDO: %d | ID_PRODUTO: %[^|] | QUANTIDADE: %d", &idLinha, idProdArquivo, &quantidade) == 3) {
                        aparar(idProdArquivo);
                        if (idLinha == idPedido) {
                            Produto produto;
                            if (carregarProduto(idProdArquivo, &produto)) printf("  - %s (x%d)\n", produto.nome, quantidade);
                            else printf("  - %s (x%d)\n", idProdArquivo, quantidade);
                            any = 1;
                        }
                    }
                }
                if (!any) printf("  nenhum item neste pedido.\n");
            }
        }
    }
    if (arquivoItens) fclose(arquivoItens);
    fclose(arquivoPedidos);
    if (!encontrou) printf("Nenhum pedido encontrado para este usuario.\n");
}

/* (editar pedido: adicionar/remover itens) */
void editarPedido(char *emailUsuario) {
    listarPedidos(emailUsuario);
    char idStr[32];
    printf("\nID do pedido para editar: ");
    lerLinha(idStr, sizeof(idStr));
    int idPedido = atoi(idStr);
    if (idPedido <= 0) { printf("ID invalido.\n"); return; }

    /* (verifica dono) */
    FILE *arquivoPedidos = fopen("pedidos.txt", "r");
    if (!arquivoPedidos) { return; }
    char linha[256];
    int pertence = 0;
    while (fgets(linha, sizeof(linha), arquivoPedidos)) {
        aparar(linha);
        if (linha[0] == '\0') continue;
        int idTemp; char emailArquivo[128]; char nota[64];
        if (sscanf(linha, "%d;%[^;];%s", &idTemp, emailArquivo, nota) == 3) {
            aparar(emailArquivo);
            if (idTemp == idPedido && strcmp(emailArquivo, emailUsuario) == 0) { pertence = 1; break; }
        }
    }
    fclose(arquivoPedidos);
    if (!pertence) { printf("Pedido nao encontrado ou nao pertence a voce.\n"); return; }

    while (1) {
        printf("\n1 - Listar itens do pedido\n2 - Adicionar produto\n3 - Remover produto\n4 - Voltar\nEscolha: ");
        char opcaoStr[8]; lerLinha(opcaoStr, sizeof(opcaoStr)); int opcao = atoi(opcaoStr);

        if (opcao == 1) {
            FILE *arquivoItens = fopen("itens_pedidos.txt", "r");
            if (!arquivoItens) { continue; }
            char linha2[512]; int any = 0;
            printf("\nItens do pedido %d:\n", idPedido);
            while (fgets(linha2, sizeof(linha2), arquivoItens)) {
                int idLinha; char idProdArquivo[128]; int quantidade;
                if (sscanf(linha2, "ID_PEDIDO: %d | ID_PRODUTO: %[^|] | QUANTIDADE: %d", &idLinha, idProdArquivo, &quantidade) == 3) {
                    aparar(idProdArquivo);
                    if (idLinha == idPedido) {
                        Produto produto;
                        if (carregarProduto(idProdArquivo, &produto)) printf("  - %s (x%d)\n", produto.nome, quantidade);
                        else printf("  - %s (x%d)\n", idProdArquivo, quantidade);
                        any = 1;
                    }
                }
            }
            if (!any) printf("  nenhum item neste pedido.\n");
            fclose(arquivoItens);
        }

        else if (opcao == 2) {
            listarProdutos();
            char idProduto[64], qtdStr[32];
            printf("ID do produto a adicionar: ");
            lerLinha(idProduto, sizeof(idProduto));
            Produto produto;
            if (!carregarProduto(idProduto, &produto)) { printf("Produto nao encontrado.\n"); continue; }
            printf("Quantidade: ");
            lerLinha(qtdStr, sizeof(qtdStr));
            int quantidade = atoi(qtdStr);
            if (quantidade <= 0) { printf("Quantidade invalida.\n"); continue; }
            FILE *arquivoItens = fopen("itens_pedidos.txt", "a");
            if (!arquivoItens) { continue; }
            fprintf(arquivoItens, "ID_PEDIDO: %d | ID_PRODUTO: %s | QUANTIDADE: %d\n", idPedido, idProduto, quantidade);
            fclose(arquivoItens);
            printf("Produto %s (x%d) adicionado.\n", produto.nome, quantidade);
        }

        else if (opcao == 3) {
            char prodRem[128];
            printf("ID do produto a remover: ");
            lerLinha(prodRem, sizeof(prodRem));
            FILE *arquivoItens = fopen("itens_pedidos.txt", "r");
            FILE *arquivoTemp = fopen("temp_itens.txt", "w");
            if (!arquivoItens || !arquivoTemp) { if (arquivoItens) fclose(arquivoItens); if (arquivoTemp) fclose(arquivoTemp); continue; }
            char linha2[512]; int removido = 0;
            while (fgets(linha2, sizeof(linha2), arquivoItens)) {
                int idLinha; char idProdArquivo[128]; int quantidade;
                if (sscanf(linha2, "ID_PEDIDO: %d | ID_PRODUTO: %[^|] | QUANTIDADE: %d", &idLinha, idProdArquivo, &quantidade) == 3) {
                    aparar(idProdArquivo);
                    if (idLinha == idPedido && strcmp(idProdArquivo, prodRem) == 0) { removido = 1; continue; }
                }
                fputs(linha2, arquivoTemp);
            }
            fclose(arquivoItens); fclose(arquivoTemp);
            remove("itens_pedidos.txt");
            rename("temp_itens.txt", "itens_pedidos.txt");
            if (removido) printf("Produto removido do pedido.\n");
            else printf("Produto nao encontrado no pedido.\n");
        }

        else if (opcao == 4) break;
        else printf("Opcao invalida.\n");
    }
}

/* (excluir pedido e seus itens) */
void excluirPedido(char *emailUsuario) {
    listarPedidos(emailUsuario);
    char idStr[32];
    printf("\nID do pedido para excluir: ");
    lerLinha(idStr, sizeof(idStr));
    int idPedido = atoi(idStr);
    if (idPedido <= 0) { printf("ID invalido.\n"); return; }

    FILE *arquivoPedidos = fopen("pedidos.txt", "r");
    FILE *arquivoTemp = fopen("temp_pedidos.txt", "w");
    if (!arquivoPedidos || !arquivoTemp) { if (arquivoPedidos) fclose(arquivoPedidos); if (arquivoTemp) fclose(arquivoTemp); return; }

    char linha[256]; int excluiu = 0;
    while (fgets(linha, sizeof(linha), arquivoPedidos)) {
        char linhaCpy[256]; strncpy(linhaCpy, linha, sizeof(linhaCpy)); linhaCpy[sizeof(linhaCpy)-1] = '\0';
        aparar(linhaCpy);
        if (linhaCpy[0] == '\0') continue;
        int idTemp; char emailArquivo[128]; char nota[64];
        if (sscanf(linhaCpy, "%d;%[^;];%s", &idTemp, emailArquivo, nota) == 3) {
            aparar(emailArquivo);
            if (idTemp == idPedido && strcmp(emailArquivo, emailUsuario) == 0) { excluiu = 1; continue; }
        }
        fputs(linha, arquivoTemp);
    }
    fclose(arquivoPedidos); fclose(arquivoTemp);
    remove("pedidos.txt");
    rename("temp_pedidos.txt", "pedidos.txt");

    /* (remover itens do pedido) */
    FILE *arquivoItens = fopen("itens_pedidos.txt", "r");
    FILE *arquivoTemp2 = fopen("temp_itens2.txt", "w");
    if (arquivoItens && arquivoTemp2) {
        char linha2[512];
        while (fgets(linha2, sizeof(linha2), arquivoItens)) {
            int idLinha;
            if (sscanf(linha2, "ID_PEDIDO: %d", &idLinha) == 1) {
                if (idLinha == idPedido) continue;
            }
            fputs(linha2, arquivoTemp2);
        }
        fclose(arquivoItens); fclose(arquivoTemp2);
        remove("itens_pedidos.txt");
        rename("temp_itens2.txt", "itens_pedidos.txt");
    } else {
        if (arquivoItens) fclose(arquivoItens);
        if (arquivoTemp2) fclose(arquivoTemp2);
    }

    if (excluiu) printf("Pedido excluido com sucesso.\n");
    else printf("Pedido nao encontrado ou nao pertence a voce.\n");
}

/* (avaliar pedido - valida nota entre 0 e 5) */
void avaliarPedido(char *emailUsuario) {
    listarPedidos(emailUsuario);
    char idStr[32];
    printf("\nID do pedido para avaliar: ");
    lerLinha(idStr, sizeof(idStr));
    int idPedido = atoi(idStr);
    if (idPedido <= 0) { printf("ID invalido.\n"); return; }

    char notaStr[64];
    int nota;
    while (1) {
        printf("Nota (0 a 5): ");
        lerLinha(notaStr, sizeof(notaStr));
        char *ptrFim = NULL;
        long val = strtol(notaStr, &ptrFim, 10);
        if (notaStr[0] == '\0' || ptrFim == notaStr || *ptrFim != '\0') {
            printf("Nota invalida! Insira um número inteiro entre 0 e 5.\n");
            continue;
        }
        if (val < 0 || val > 5) {
            printf("Nota fora do intervalo! Deve ser entre 0 e 5.\n");
            continue;
        }
        nota = (int) val;
        break;
    }

    FILE *arquivoPedidos = fopen("pedidos.txt", "r");
    FILE *arquivoTemp = fopen("temp_pedidos.txt", "w");
    if (!arquivoPedidos || !arquivoTemp) { if (arquivoPedidos) fclose(arquivoPedidos); if (arquivoTemp) fclose(arquivoTemp); return; }

    char linha[256]; int achou = 0;
    while (fgets(linha, sizeof(linha), arquivoPedidos)) {
        char linhaCpy[256]; strncpy(linhaCpy, linha, sizeof(linhaCpy)); linhaCpy[sizeof(linhaCpy)-1] = '\0';
        aparar(linhaCpy);
        if (linhaCpy[0] == '\0') continue;
        int idTemp; char emailArquivo[128]; char notaOld[64];
        if (sscanf(linhaCpy, "%d;%[^;];%s", &idTemp, emailArquivo, notaOld) == 3) {
            aparar(emailArquivo);
            if (idTemp == idPedido && strcmp(emailArquivo, emailUsuario) == 0) {
                fprintf(arquivoTemp, "%d;%s;%d\n", idTemp, emailArquivo, nota);
                achou = 1;
                continue;
            }
        }
        fputs(linha, arquivoTemp);
    }
    fclose(arquivoPedidos); fclose(arquivoTemp);
    remove("pedidos.txt");
    rename("temp_pedidos.txt", "pedidos.txt");

    if (achou) printf("Avaliacao registrada.\n");
    else printf("Pedido nao encontrado ou nao pertence a voce.\n");
}

/* (login - arquivo usuarios.txt formato: email;senha;nome) */
int login(char *emailUsuario) {
    FILE *arquivo = fopen("usuarios.txt", "r");
    if (!arquivo) { return 0; }
    char email[128], senha[128];
    printf("Email: ");
    lerLinha(email, sizeof(email));
    printf("Senha: ");
    lerLinha(senha, sizeof(senha));

    char linha[512];
    while (fgets(linha, sizeof(linha), arquivo)) {
        aparar(linha);
        if (linha[0] == '\0') continue;
        char *token;
        char emailArquivo[128], senhaArquivo[128], nomeArquivo[256];
        token = strtok(linha, ";");
        if (!token) continue;
        strncpy(emailArquivo, token, sizeof(emailArquivo)); emailArquivo[sizeof(emailArquivo)-1] = '\0'; aparar(emailArquivo);
        token = strtok(NULL, ";");
        if (!token) continue;
        strncpy(senhaArquivo, token, sizeof(senhaArquivo)); senhaArquivo[sizeof(senhaArquivo)-1] = '\0'; aparar(senhaArquivo);
        token = strtok(NULL, ";");
        if (!token) continue;
        strncpy(nomeArquivo, token, sizeof(nomeArquivo)); nomeArquivo[sizeof(nomeArquivo)-1] = '\0'; aparar(nomeArquivo);
        if (strcmp(email, emailArquivo) == 0 && strcmp(senha, senhaArquivo) == 0) {
            strcpy(emailUsuario, emailArquivo);
            printf("Login realizado! Bem vindo(a), %s\n", nomeArquivo);
            fclose(arquivo);
            return 1;
        }
    }
    fclose(arquivo);
    return 0;
}

/* (cadastrar usuario) */
void cadastrarUsuario() {
    char email[128], senha[128], nome[256];

    do {
        printf("Nome completo: ");
        lerLinha(nome, sizeof(nome));
        printf("E-mail: ");
        lerLinha(email, sizeof(email));
        if (!validarEmail(email)) printf("Email invalido! Deve conter '@' e '.'.\n");
    } while (!validarEmail(email));

    do {
        printf("Senha (min 7 caracteres): ");
        lerLinha(senha, sizeof(senha));
        if (!validarSenha(senha)) printf("Senha muito curta! Tente novamente.\n");
    } while (!validarSenha(senha));

    FILE *arquivo = fopen("usuarios.txt", "a");
    if (!arquivo) { return; }
    fprintf(arquivo, "%s;%s;%s\n", email, senha, nome);
    fclose(arquivo);
    printf("Usuario cadastrado com sucesso!\n");
}

/* (menu do usuario) */
void menuUsuario(char *emailUsuario) {
    while (1) {
        printf("\n=== MENU DO USUARIO ===\n");
        printf("1 - Listar produtos\n");
        printf("2 - Criar pedido\n");
        printf("3 - Editar pedido\n");
        printf("4 - Excluir pedido\n");
        printf("5 - Listar meus pedidos\n");
        printf("6 - Avaliar pedido\n");
        printf("7 - Sair\n");
        printf("Escolha: ");
        char op[8]; lerLinha(op, sizeof(op)); int opc = atoi(op);
        if (opc == 1) listarProdutos();
        else if (opc == 2) cadastrarPedido(emailUsuario);
        else if (opc == 3) editarPedido(emailUsuario);
        else if (opc == 4) excluirPedido(emailUsuario);
        else if (opc == 5) listarPedidos(emailUsuario);
        else if (opc == 6) avaliarPedido(emailUsuario);
        else if (opc == 7) break;
        else printf("Opcao invalida.\n");
    }
}

/* (main) */
int main() {
    while (1) {
        printf("\n=== FAST DELIVERY INFORMATIC ===\n");
        printf("1 - Login\n");
        printf("2 - Cadastrar usuario\n");
        printf("3 - Sair\n");
        printf("Escolha: ");
        char op[8]; lerLinha(op, sizeof(op)); int opc = atoi(op);

        if (opc == 1) {
            char emailUsuario[128];
            if (login(emailUsuario)) {
                menuUsuario(emailUsuario);
            } else {
                printf("E-mail ou senha incorretos.\n");
            }
        } else if (opc == 2) {
            cadastrarUsuario();
        } else if (opc == 3) {
            printf("Encerrando...\n");
            return 0;
        } else {
            printf("Opcao invalida.\n");
        }
    }
    return 0;
}

