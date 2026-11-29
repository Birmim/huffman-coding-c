#include <stdio.h>
#include <string.h>
#include <math.h>
#include "vector_and_tree.h"
#include "comp_and_decomp.h"


// Entropia da fonte, tem que ser chamada antes do build_tree
// porque depois dele a lista de nos deixa de existir
double entropy(long long bytes, node * vec)
{
    if(vec == NULL)
    {
        return 0;
    }

    double h = 0;
    double prob = (double)(vec->byte_quantity)/bytes;
    h = -(prob * log2(prob));
    return h +  entropy(bytes, vec->next_node);
}

// Conta quantos bits os dados compactados ocupam, sem contar o cabecalho
// level comeca com 0, so as folhas contam: quantidade do byte * tamanho do codigo
long long count_bits(node* node_p, int level)
{
    if(node_p == NULL)
    {
        return 0;
    }

    if(node_p->left_node == NULL)
    {
        return node_p->byte_quantity * level;
    }

    return count_bits(node_p->left_node, level + 1) + count_bits(node_p->right_node, level + 1);
}

int comp(char *arg) {

    // Pega o node da saida e adiciona d
    char new_file_name[500];

    if (strlen(arg) + strlen(".huff") >= sizeof(new_file_name))
    {
        fprintf(stderr, "Nome do arquivo muito grande\n");
        return 1;
    }
    snprintf(new_file_name, sizeof(new_file_name), "%s.d", arg);

    FILE *fp = fopen(arg, "rb");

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

    // Calcula a entropia //
    double h = 0;
    long long int count = 0;

    // Conta a quantidade de bytes
    while(fgetc(fp) != EOF)
    {
        count++;
    }
    rewind(fp);

    // Formula da entropia
    h = entropy(count, vector_pointer);

    ////  Constroi a arvore de Huffman  ////
    node* tree_pointer = build_tree(vector_pointer);

    
    // Abre o novo arquivo com a nossa extensão
    FILE *new_fp = fopen(new_file_name, "wb");

    // Confere se foi possivel criar o novo arquivo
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
    long header_size = ftell(new_fp);

    // Arquivo vazio nao tem arvore nem bits
    if (tree_pointer != NULL)
    {
        char codes[256][256];
        char path[256];
        fill_codes(tree_pointer, 0, path, codes);

        write_header(new_fp, tree_pointer);
        header_size = ftell(new_fp);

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

    // Guarda o que vai ser mostrado antes de deletar a arvore
    long compressed_size = ftell(new_fp);
    long long bits = count_bits(tree_pointer, 0);

    del_tree(tree_pointer);
    fclose(fp);

    if (fclose(new_fp) != 0) {
        perror("Erro ao gravar arquivo de saida");
        return 1;
    }

    // Comprimento medio do codigo em bits por byte, arquivo vazio fica com 0
    double l = 0;
    if (total > 0)
        l = (double)bits / total;

    printf("A entropia é %lf \n", h);
    printf("O comprimento medio do codigo é %lf \n", l);
    printf("A taxa de compressão é %lf \n", (double)total / compressed_size);
    printf("O tamanho do cabecalho é %ld bytes \n", header_size);
    printf("O zero-padding tem %lld bits \n", (8 - bits % 8) % 8);

    return 0;
}

int decomp(char *arg) {
    
    // Troca o .d por .r para ser possivel identificar que esta compactado 
    char new_file_name[500];
    size_t len = strlen(arg);

    // Confere se o nome passado é menor que 500, pois 500 é o numero maximo de caracter do nosso vetor
    if (len + strlen(".dec") >= sizeof(new_file_name))
    {
        fprintf(stderr, "Nome do arquivo muito grande\n");
        return 1;
    }

    // Copia o nome que o usuario passou para o nome do nosso novo arquivo
    strcpy(new_file_name, arg);

    // posiciona o "\0"
    if (len > 2 && strcmp(arg + len - 2, ".d") == 0)
        new_file_name[len - 2] = '\0';

    // Concatena o nome do arquivo com o .r
    strcat(new_file_name, ".r");
    
    // Abre o arquivo compactado
    FILE *fp = fopen(arg, "rb");

    if (fp == NULL) {
        perror("Erro ao abrir arquivo");
        return 1;
    }

    long long total = read_count(fp);

    FILE *new_fp = fopen(new_file_name, "wb");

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