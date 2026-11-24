#include <stdio.h>
#include <string.h>
#include "vector_and_tree.h"

int main(int argc, char *argv[]) {
    if (argc != 3 || strcmp(argv[1], argv[2]) == 0) {
        fprintf(stderr, "Uso: decomp entrada saida (nomes diferentes) \n");
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");

    if (fp == NULL) {
        perror("Erro ao abrir arquivo");
        return 1;
    }

    long long total = read_count(fp);

    FILE *new_fp = fopen(argv[2], "wb");

    if (new_fp == NULL) {
        perror("Erro ao criar arquivo de saida");
        fclose(fp);
        return 1;
    }

    // Total 0 e o arquivo vazio, que nao tem arvore
    if (total > 0)
    {
        node* tree_pointer = get_tree(fp, 0);

        decode_data(fp, new_fp, tree_pointer, total);

        del_tree(tree_pointer);
    }

    fclose(fp);

    if (fclose(new_fp) != 0) {
        perror("Erro ao gravar arquivo de saida");
        return 1;
    }

    return 0;
}
