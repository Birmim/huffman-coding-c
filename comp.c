#include <stdio.h>
#include <string.h>
#include "vector_and_tree.h"

int main(int argc, char *argv[]) {
    if (argc != 3 || strcmp(argv[1], argv[2]) == 0) {
        fprintf(stderr, "Uso: comp entrada saida (nomes diferentes) \n");
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");

    if (fp == NULL) {
        perror("Erro ao abrir arquivo");
        return 1;
    }

    int byte;
    node* vector_pointer = NULL;
    while ((byte = fgetc(fp)) != EOF)
    {
        unsigned char u_byte = (unsigned char)byte;

        add_to_vector(&vector_pointer, u_byte);
    }
    rewind(fp);

    node* tree_pointer = build_tree(vector_pointer);

    FILE *new_fp = fopen(argv[2], "wb");

    if (new_fp == NULL) {
        perror("Erro ao criar arquivo de saida");
        del_tree(tree_pointer);
        fclose(fp);
        return 1;
    }

    // A raiz guarda a soma de todos os bytes do arquivo
    long long total = 0;
    if (tree_pointer != NULL)
        total = tree_pointer->byte_quantity;

    write_count(new_fp, total);

    // Arquivo vazio nao tem arvore nem bits
    if (tree_pointer != NULL)
    {
        char codes[256][256];
        char path[256];
        fill_codes(tree_pointer, 0, path, codes);

        write_header(new_fp, tree_pointer);

        unsigned char buffer = 0;
        int nbits = 0;

        while ((byte = fgetc(fp)) != EOF)
        {
            unsigned char u_byte = (unsigned char)byte;

            char* code = codes[u_byte];
            for (int i = 0; code[i] != '\0'; i++)
                write_bit(new_fp, code[i] - '0', &buffer, &nbits);
        }

        flush_bits(new_fp, &buffer, &nbits);
    }

    del_tree(tree_pointer);
    fclose(fp);

    if (fclose(new_fp) != 0) {
        perror("Erro ao gravar arquivo de saida");
        return 1;
    }

    return 0;
}
