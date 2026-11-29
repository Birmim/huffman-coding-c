#include <stdio.h>
#include <string.h>
#include "comp_and_decomp.h"


int main(int argc, char *argv[])
{
    // Confere se tem apenas 3 argumentos
    // Confere se o segundo argumento é um -c ou -d
    if (argc != 3 || (strcmp(argv[1], "-c") != 0 && strcmp(argv[1], "-d") != 0))
    {
        fprintf(stderr, "Passe argumento HuffCompacter -c ou -d e por fim o arquivo que deve ser compactado \n");
        return 1;
    }

    // Se o segundo armuento for c passa o vetor do arquivo para o comp
    // Se for -d passa para o decomp
    if(strcmp(argv[1], "-c") == 0)
    {
        return comp(argv[2]);
    }
    else return decomp(argv[2]);

}
