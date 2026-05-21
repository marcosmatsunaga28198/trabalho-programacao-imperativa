#include <stdio.h>
#include <string.h>
#include <stdlib.h>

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
    char entrada[1024];
    char letra[50];

    printf("bom dia, digite a letra \"c\" para criptografar ou a letra \"d\" para descriptografar.\n");
    printf("Use o arquivo teste.txt para escrever a menssagem que queira criptografar.\n");
    printf("Use o arquivo saidacriptado.txt para escrever a messagem que queira descriptografar.\n");
    
    fgets(letra, sizeof(letra), stdin);
    if(letra[0] != 'c' && letra[0] != 'd'){
        
        printf("digitou errado, a entrada deve ser c ou d  \n");
        return(1);
    }
    
    if(letra[0] == 'c'){
        
        arquivo = fopen("teste.txt","r");
        if(arquivo == NULL){

            printf("erro ao abrir arquivo \n");
            return 1;
        }
        
        arquivoCriptado = fopen("saidacriptado.txt", "w");
        if(arquivoCriptado == NULL){

            printf("erro no arquivo criptografado de saida");
            return 1;
        }
        
        //realliza a leitura de cada linha do arquivo, criptografa e coloca no novo arquivo 
        while(fgets(entrada, sizeof(entrada), arquivo)){

            criptografa(entrada);
            fprintf(arquivoCriptado, "%s", entrada);
        }

        fclose(arquivo);
        fclose(arquivoCriptado);
        printf("voce criptografou o arquivo teste.txt veja o resultado no arquivo saidacriptado.txt\n");
        
    }else{
        arquivo = fopen("saidacriptado.txt","r");
        if(arquivo == NULL){
        
            printf("erro ao abrir arquivo \n");
            return 1;
        }
        
        arquivoDescriptografado = fopen("arquivoDescriptografado.txt", "w");
            if(arquivoDescriptografado == NULL){

            printf("erro no arquivo  descritografado de saida");
            return 1;
            }
            
        //realliza a leitura de cada linha do arquivo, descritografa e coloca no novo aquivo
        while(fgets(entrada, sizeof(entrada), arquivo)){

            descritografa(entrada);
            fprintf(arquivoDescriptografado, "%s", entrada);
        }

        fclose(arquivo);
        fclose(arquivoDescriptografado);
        printf("voce descriptografou o arquivo saidacriptado.txt veja o resultado no arquivo arquivoDescriptografado.txt.\n");
    }
    
    
    return 0;

}

// a critografia utiliza o indice i para de decidir que tipo de criptografia cada
// letra vai recebe. Por exemplo se o indice i for primo a forma de criptografia e e diferente do padrão
void criptografa(char *linha){
    int quantidadeDeLetra = strlen(linha);

    for(int i = 0; i < quantidadeDeLetra; i++){

        if(linha[i] == '\n'){

            continue;
        }
 
        if(primo(i) == 1){

            linha[i] = linha[i] + 5;
        }else if(perfeito(i) == 1){

            linha[i] = linha[i] ^ 7;
        }else if(i % 10 == 0){

            linha[i] = linha[i] - 1;
        }else if(i % 2 == 0){

            linha[i] = linha[i] - 2;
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

            linha[i] = linha[i] ^ 7;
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
