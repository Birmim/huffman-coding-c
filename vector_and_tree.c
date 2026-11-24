#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "vector_and_tree.h"



// Cria um no para um byte
// retorna um ponteiro para esse no
node* create_node(long int size_of_node, unsigned char byte)
{
    node* new_node_p = malloc(size_of_node);

    if (new_node_p == NULL)
    {
        return NULL;
    }

    new_node_p->byte_val = byte;
    new_node_p->byte_quantity = 1;
    new_node_p->next_node = NULL;
    new_node_p->left_node = NULL;
    new_node_p->right_node = NULL;

    return new_node_p;
}


// Adiciona um byte ao vetor
// Se esse byte ja existir soma um ao contador de bytes
// Se não aloca esse byte no vetor

void add_to_vector(node **node_p, unsigned char byte)
{
    if (*node_p == NULL)
    {
        long int size_of_node = sizeof(**node_p);
        node *new_node_p = create_node(size_of_node, byte);

        if (new_node_p == NULL)
        {
            fprintf(stderr, "A memoria nao pode ser alocada\n");
            exit(EXIT_FAILURE);
        }

        *node_p = new_node_p;
    }
    else if ((*node_p)->byte_val == byte)
    {
        (*node_p)->byte_quantity += 1;
    }
    else
    {
        add_to_vector(&(*node_p)->next_node, byte);
    }
}

// Deleta a arvore e os seus ponteiros
void del_tree(node *first_tree_node)
{
    if(first_tree_node == NULL)
    {
        return;
    }
    del_tree(first_tree_node->left_node);
    del_tree(first_tree_node->right_node);
    free(first_tree_node);
}


// Reorganiza o vetor da menor
// quantidade de bytes para o maior
node *insertion_sort(node *node_p)
{
    node *new_list = NULL;
    node *temp = node_p;
    
    while(temp != NULL)
    {
        node *next = temp->next_node;

        if (new_list == NULL || temp->byte_quantity < new_list->byte_quantity)
        {
            temp->next_node = new_list;
            new_list = temp;
        }
        else
        {
            node *pointer = new_list;
            while(pointer->next_node != NULL && pointer->next_node->byte_quantity <= temp->byte_quantity)
            {
                pointer = pointer->next_node;
            }

            temp->next_node = pointer->next_node;
            pointer->next_node = temp; 
        }
        temp = next;

    }
    return new_list;
}



// Junta os nos em uma arvore
node* build_tree(node* node_p)
{
    node_p = insertion_sort(node_p);

    if(node_p == NULL || node_p->next_node == NULL)
    {
        return node_p;

    }
    else if( node_p->next_node->next_node != NULL)
    {
        node* temp = node_p->next_node->next_node;

        unsigned char byte = 0;
        long int size_of_node = sizeof(*node_p);
        node *new_node_p = create_node(size_of_node, byte);

        if (new_node_p == NULL)
        {
            fprintf(stderr, "A memoria nao pode ser alocada\n");
            exit(EXIT_FAILURE);
        }

        new_node_p->left_node = node_p->next_node;
        new_node_p->right_node = node_p;

        new_node_p->next_node = temp;
        new_node_p->byte_quantity = new_node_p->right_node->byte_quantity + new_node_p->left_node->byte_quantity;

        node_p->next_node->next_node = NULL;
        node_p->next_node = NULL;

        return build_tree(new_node_p);
    }
    else
    {
        unsigned char byte = 0;
        long int size_of_node = sizeof(*node_p);
        node *new_node_p = create_node(size_of_node, byte);

        if (new_node_p == NULL)
        {
            fprintf(stderr, "A memoria nao pode ser alocada\n");
            exit(EXIT_FAILURE);
        }


        new_node_p->left_node = node_p->next_node;
        new_node_p->right_node = node_p;
        new_node_p->byte_quantity = new_node_p->right_node->byte_quantity + new_node_p->left_node->byte_quantity;

        node_p->next_node = NULL;

        return new_node_p;
    }
       
    
}

// Guarda em codes o codigo de cada byte, como texto de '0' e '1'
// level comeca com 0, esquerda e '0' e direita e '1'
// path e compartilhado entre as chamadas, cada irmao sobrescreve a posicao level
void fill_codes(node* node_p, int level, char* path, char codes[256][256])
{
    if(node_p == NULL)
        return;

    if(node_p->left_node == NULL)
    {
        path[level] = '\0';
        strcpy(codes[node_p->byte_val], path);
        return;
    }

    path[level] = '0';
    fill_codes(node_p->left_node, level + 1, path, codes);

    path[level] = '1';
    fill_codes(node_p->right_node, level + 1, path, codes);

}

// Recebe a arvore e o file em branco
// Escreve o header do file
// A arvore ja deve estar construida e nao pode ser NULL
void write_header(FILE* file_p, node* node_p)
{
    if(node_p->left_node != NULL)
    {
        fputc(0, file_p);
        write_header(file_p, node_p->left_node);
        write_header(file_p, node_p->right_node);   
    }
    else 
    {
        fputc(1, file_p);
        fputc(node_p->byte_val, file_p);
    }

}


// Recebe o file e devolve o ponteiro para a arvore
// level comeca com 0, e serve para recusar arquivos com arvore impossivel
node* get_tree(FILE* file_p, int level)
{
    if (level > 255)
    {
        fprintf(stderr, "Arquivo invalido\n");
        exit(EXIT_FAILURE);
    }

    int byte = fgetc(file_p);

    if (byte == EOF)
    {
        fprintf(stderr, "Arquivo incompleto\n");
        exit(EXIT_FAILURE);
    }

    if (byte != 0 && byte != 1)
    {
        fprintf(stderr, "Arquivo invalido\n");
        exit(EXIT_FAILURE);
    }

    node* new_node_p = create_node(sizeof(node), 0);

    if (new_node_p == NULL)
    {
        fprintf(stderr, "A memoria nao pode ser alocada\n");
        exit(EXIT_FAILURE);
    }

    if (byte == 1)
    {
        byte = fgetc(file_p);

        if (byte == EOF)
        {
            fprintf(stderr, "Arquivo incompleto\n");
            exit(EXIT_FAILURE);
        }

        new_node_p->byte_val = (unsigned char)byte;

        return new_node_p;
    }

    new_node_p->left_node = get_tree(file_p, level + 1);
    new_node_p->right_node = get_tree(file_p, level + 1);

    return new_node_p;
}

// Grava a quantidade total de bytes em 8 bytes
// Do menos significativo para o mais significativo
void write_count(FILE* file_p, long long count)
{
    long long byte;
    for(int i = 0; i < 8; i++)
    {
        byte = (count >> (8 * i)) & 255;
        fputc((int)byte, file_p);
    }
}

// Le a quantidade total de bytes gravada por write_count
long long read_count(FILE* file_p)
{
    long long byte;
    long long value = 0;
    for(int i = 0; i < 8; i++)
    {
        byte = fgetc(file_p);
        if(byte == EOF)
        {
            fprintf(stderr, "Arquivo incompleto\n");
            exit(EXIT_FAILURE);
        }

        value |= (long long)((unsigned long long)byte << (8 * i));
    }

    if(value < 0)
    {
        fprintf(stderr, "Arquivo invalido\n");
        exit(EXIT_FAILURE);
    }

    return value;
}

// Coloca um bit no buffer, os bits entram do mais significativo para o menos
// Quando o buffer chega a 8 bits, grava o byte no file
void write_bit(FILE* file_p, int bit, unsigned char* buffer, int* nbits)
{
    *buffer = (unsigned char)((*buffer << 1) | bit);
    (*nbits)++;

    if(*nbits == 8)
    {
        fputc(*buffer, file_p);
        *buffer = 0;
        *nbits = 0;
    }
}

// Grava os bits que sobraram no buffer, completando o byte com zeros
void flush_bits(FILE* file_p, unsigned char* buffer, int* nbits)
{
    if(*nbits > 0)
    {
        *buffer = (unsigned char)(*buffer << (8 - *nbits));
        fputc(*buffer, file_p);
        *buffer = 0;
        *nbits = 0;
    }
}

// Le os bits de in e escreve os bytes originais em out
// Para quando escrever total bytes, ignorando o preenchimento do ultimo byte
// tree nao pode ser NULL, quem chama so usa essa funcao se total > 0
void decode_data(FILE* in, FILE* out, node* tree, long long total)
{
    if(tree->left_node == NULL)
    {
        for(long long i = 0; i < total; i++)
        {
            fputc(tree->byte_val, out);
        }
        return;
    }

    node* current = tree;
    long long written = 0;

    while(written < total)
    {
        int byte = fgetc(in);

        if(byte == EOF)
        {
            fprintf(stderr, "Arquivo incompleto\n");
            exit(EXIT_FAILURE);
        }

        for(int bit = 7; bit >= 0 && written < total; bit--)
        {
            if((byte >> bit) & 1)
                current = current->right_node;
            else
                current = current->left_node;

            if(current->left_node == NULL)
            {
                fputc(current->byte_val, out);
                written++;
                current = tree;
            }
        }
    }
}