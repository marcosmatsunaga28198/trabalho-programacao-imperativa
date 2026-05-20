#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

void criptografa(char *linha);
void descritografa(char *linha);
int primo(int numero);
int perfeito(int numero);

int main(){
    FILE *arquivo;
    FILE *arquivoCriptado;
    FILE *arquivoDescriptografado;

    int conta = 0;
    char saida;
    char entrada[50];


    // definindo as entradas e saida do arquivos 
    arquivoDescriptografado = fopen("arquivoDescriptografado.txt", "w");
    if(arquivoDescriptografado == NULL){

        printf("erro no arquivo  descritografado de saida");
        return 1;
    }

    arquivoCriptado = fopen("saidacriptado.txt", "w");
    if(arquivoCriptado == NULL){

        printf("erro no arquivo criptografado de saida");
        return 1;
    }

    arquivo = fopen("teste.txt","r");
    if(arquivo == NULL){

        printf("erro ao abrir arquivo \n");
        return 1;
    }

    
    //realliza a leitura de cada linha do arquivo, criptografa e coloca no novo arquivo 
    while(fgets(entrada, sizeof(entrada), arquivo)){

        criptografa(entrada);
        fprintf(arquivoCriptado, "%s", entrada);
    }

    fclose(arquivo);
    fclose(arquivoCriptado);

    arquivo = fopen("saidacriptado.txt","r");
    if(arquivo == NULL){
        
        printf("erro ao abrir arquivo \n");
        return 1;
    }
    
    //realliza a leitura de cada linha do arquivo, descritografa e coloca no novo aquivo
    while(fgets(entrada, sizeof(entrada), arquivo)){

        descritografa(entrada);
        fprintf(arquivoDescriptografado, "%s", entrada);
    }

    fclose(arquivo);
    fclose(arquivoDescriptografado);

    return 0;

}

// a critografia utiliza o indice i para de decidir que tipo de criptografia cada
// letra vai recebe. Por exemplo se o numero i for primo a forma de descolcamento e e diferente do padrão
void criptografa(char *linha){
    int quantidadeDeLetra = strlen(linha);

    for(int i = 0; i < quantidadeDeLetra; i++){

        if(linha[i] == '\n'){

            continue;
        }
 
        if(primo(i) == 1){

            linha[i] = linha[i] + 5;
        }else if(perfeito(i) == 1){

            linha[i] = linha[i] + 7;
        }else if(i % 10 == 0){

            linha[i] = linha[i] - 1;
        }else if(i % 2 == 0){

            linha[i] = linha[i] -2;
        }else{

            linha[i] = linha[i] - 3;
        }
    }
}

void descritografa(char *linha){
    int quantidadeDeLetra = strlen(linha);

    for(int i = 0; i < quantidadeDeLetra; i++){

        if(linha[i] == '\n'){

            continue;
        }

        if(primo(i) == 1){

            linha[i] = linha[i] - 5;
        }else if(perfeito(i) == 1){

            linha[i] = linha[i] - 7;
        }else if(i % 10 == 0){

            linha[i] = linha[i] + 1;
        }else if(i % 2 == 0){

            linha[i] = linha[i] +2;
        }else{

            linha[i] = linha[i] + 3;
        }
    }
}


int primo(int numero){
    if(numero <= 1){

        return 0;
    }
    for(int i = 2; i < numero; i++){

        if ( numero % i == 0){

            return 0;
        }
    }

    return 1;
}

int perfeito(int numero){
    if(numero <= 1){

        return 0;
    }

    int soma = 0;

    for( int i = 1; i < numero; i ++){

        if(numero % i == 0){

            soma = soma + i;
        }
    }
    if(soma == numero){

        return 1;
    }

    return 0;
}

