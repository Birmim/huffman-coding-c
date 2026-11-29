#ifndef VECTOR_AND_TREE_H
#define VECTOR_AND_TREE_H

#include <stdio.h>
// Define o no
// Ele contem qual o byte e a quantidade de bytes
// E tambem o endereço do proximo no
// Esse no é o mesmo usado ao construir a arvore
// Por isso contem esqueda e direita
typedef struct node
{
    unsigned char byte_val;
    long long int byte_quantity;
    struct node *next_node;
    struct node *left_node;
    struct node *right_node;
} node;


// Adiciona um byte ao vetor
// Se esse byte ja existir soma um ao contador de bytes
// Se não aloca esse byte no vetor
void add_to_vector(node **node_p, unsigned char byte);

// Deleta a arvore e os seus ponteiros
void del_tree(node *first_tree_node);


// Reorganiza o vetor da menor
// quantidade de bytes para o maior
node* insertion_sort(node *node_p);

// Controi a arvore seguindo as regras do codigo de Huffman
node* build_tree(node* node_p);

// Guarda em codes o codigo de cada byte, level comeca com 0
void fill_codes(node* node_p, int level, char* path, char codes[256][256]);

// Escreve a arvore no file
void write_header(FILE* file_p, node* node_p);

// Le a arvore do file, level comeca com 0
node* get_tree(FILE* file_p, int level);

// Escreve e le a quantidade total de bytes, em 8 bytes
void write_count(FILE* file_p, long long count);
long long read_count(FILE* file_p);

// Escreve bits no file, de 8 em 8
// flush_bits grava o que sobrou no fim
void write_bit(FILE* file_p, int bit, unsigned char* buffer, int* nbits);
void flush_bits(FILE* file_p, unsigned char* buffer, int* nbits);

// Le os bits de in e escreve os bytes originais em out
void decode_data(FILE* in, FILE* out, node* tree, long long total);


#endif
