#ifndef COMP_AND_DECOMP_H
#define COMP_AND_DECOMP_H
#include "vector_and_tree.h"

// Entropy
double entropy(long long bytes, node * vec);

// Conta os bits dos dados compactados
long long count_bits(node* node_p, int level);

// Compacta o arquivo e mostra a entropia, o comprimento medio e a taxa
int comp(char *arg);

// Descompacta o arquivo
int decomp(char *arg);

#endif
