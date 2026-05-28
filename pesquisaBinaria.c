
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


typedef struct{

    int hora;
    int minuto;

}Hora; 

typedef struct{
    
    int dia;
    int mes;
    int ano; 

}Data; 

typedef struct{

    int id;
    char* nome;
    char* cidade; 
    int capacidade;
    double avaliacao;

    int n_tipos_de_cozinha;
    char** tipos_de_cozinha; 
    int faixa_preco; 

    Hora horario_abertura;
    Hora horario_fechamento; 

    Data data_abertura;
    bool aberto; 

}Restaurante; 

typedef struct{

    int tamanho; 
    Restaurante** restaurantes; 


}Colecao_restaurantes; 


//prototipos:

// --- PROTÓTIPOS DAS FUNÇÕES ---
char* meu_strdup(char* s);
int n_tipos(char* s);
void atribuir_tipos(Restaurante* r, char* tipos_cozinha);
int parse_preco(char* s);
Hora parse_hora_div(char* s, int pos);
Data parse_data(char* s); 
bool parse_bool(char* s);
void formatar_hora(Hora* h, char* buffer);
void formatar_data(Data* d, char* buffer);

//NOVAS FUNCOES PARA SELECAO
void ordenar_selecao(Restaurante** lista, int tam_atual); 
void criar_log(double tempo);


//Funcoes Hora ================


Hora parse_hora(char* s){//recebo uma string s no formato hora:minuto

    Hora h;  //crio uma nova hora

    sscanf(s,"%d:%d", &h.hora, &h.minuto); //sscanf le a propria string e separa hora e minuto da nova hora

    return h; 
}

void formatar_hora(Hora* h, char* buffer){ //vou precisar da hora e de um buffer para printar a hora formatada


    sprintf(buffer,"%02d:%02d", h->hora,h->minuto);//sprintf "printa" o resultado dentro da string buffer, com os placeholders de hora e minuto
}

//Funcoes Data ================



Data parse_data(char* s){

 Data d; //crio uma nova data para returnar

 sscanf(s,"%04d-%02d-%02d", &d.ano,&d.mes,&d.dia); //leio a string s e separo os placeholders

 return d; 
}

void formatar_data(Data* d, char* buffer){
    
    sprintf(buffer,"%02d/%02d/%04d", d->dia, d->mes,d->ano); //printo na string do buffer as / com os placeholders para atrubutos da data

}

//================== Struct restaurante ==============================



Restaurante* parse_restaurante(char* s){//nessa funcao que vou criar o restaurante a partir da string

 Restaurante* r = (Restaurante*) malloc(sizeof(Restaurante));//preciso usar malloc para retornar o ponteiro para o restaurante

 char partes[10][100]; 

 int j = 0; //j vai percorrer a string

    for(int i = 0; i < 10; i++){//a cada iteracao de i vou separar uma parte da string

        int k = 0; 

        for(; s[j] != '\0' && s[j] != ',';j++,k++){//k vai ser o indice da nova string e j vai ser o da string total

            partes[i][k] = s[j];
            
        }

        partes[i][k] = '\0'; //termino a nova string aqui
        
        if(s[j] != '\0'){j++;} //pulo a virgula aqui
        
    }//### Ate aqui ja separei a string em partes =======

    r->id = atoi(partes[0]);
    r->nome = meu_strdup(partes[1]);
    r->cidade = meu_strdup(partes[2]);
    r->capacidade = atoi(partes[3]);
    r->avaliacao = atof(partes[4]);

    r->n_tipos_de_cozinha = n_tipos(partes[5]);
    r->tipos_de_cozinha = (char**) malloc(r->n_tipos_de_cozinha * sizeof(char*));
    atribuir_tipos(r, partes[5]);

    r->faixa_preco = parse_preco(partes[6]); 

    r->horario_abertura = parse_hora_div(partes[7],1);
    r->horario_fechamento = parse_hora_div(partes[7],2); 

    r->data_abertura = parse_data(partes[8]);
    r->aberto = parse_bool(partes[9]); 

 return r; 
}

// ====== FUNCOES AUXILIARES do parse restaurante ==============

char* meu_strdup(char* s) { //#####################
    int tam = 0;
    while(s[tam] != '\0') tam++; // conta o tamanho manual 
    
    char* novo = (char*) malloc((tam + 1) * sizeof(char));
    for(int i = 0; i <= tam; i++) {
        novo[i] = s[i]; // copia caractere por caractere
    }
    return novo;
}

int n_tipos(char* s){

    if (s == NULL || s[0] == '\0') {//se for vazio, tratamos como zero
        return 0;
    }

    int contador = 1;//contador vai ser o numero de ponto e virgula que separa os tipos de cozinha
    int j = 0; //j vai percorrer o array

    while (s[j] != '\0') {
        if (s[j] == ';') {
            contador++;
        }
        j++;
    }

    return contador;
}

void atribuir_tipos(Restaurante* r, char* tipos_cozinha){ //atribuir tipos de cozinha #########

    int j = 0; //j vai percorrer os tipos de cozinha

    for(int i = 0; i < r->n_tipos_de_cozinha; i++){//cada i vai representar um tipo de cozinha

        char buffer[100]; 
        int k = 0; //k vai percorrer o buffer

        while(tipos_cozinha[j] != '\0' && tipos_cozinha[j] != ';'){ //enquanto nao encontrar o fim da string ou ; 

            buffer[k] = tipos_cozinha[j]; //vou copiar para o buffer o tipo de cozinha correspondente da pos da string atual (j)
            j++;
            k++;
        }
        buffer[k] = '\0';//finaliza a string do buffer

        if(tipos_cozinha[j] == ';') {j++;} //pulo o ponto e virgula se tiver; 

        r->tipos_de_cozinha[i] = meu_strdup(buffer); //copia a nova string para o tipo_de_cozinha
    }

}

int parse_preco(char* s){

    int j = 0; //j vai percorrer a string
    int i = 0; //i vai contar os $

    while(s[j] != '\0'){

        if(s[j] == '$'){i++;}//para cada $ vou incrementar em 1 o contador
        j++;
    
    }

    return i; 
}

Hora parse_hora_div(char* s, int pos){//recebe uma string HH:HH-HH:HH

    char bufferA[100]; //vou ter dois buffers e vou escolher eles dependendo da posicao
    char bufferB[100];
    int a = 0;      //variavel correspondente ao indice de cada buffer
    int b = 0; 
    int j = 0; //j vai percorrer a string

    while(s[j] != '-'){ //vou percorrer ate o -

        bufferA[a] = s[j];//copiando os caracteres
        a++;
        j++;
    }
    bufferA[a] = '\0';
    j++;
    while(s[j] != '\0'){ //mesma coisa pra segunda parte so que ate o \0
        bufferB[b] = s[j];
        b++;
        j++;
    }
    bufferB[b] = '\0'; 

    if(pos == 1){return parse_hora(bufferA);}//agora que tenho a string separada aplico o parse_hora
    else return parse_hora(bufferB);
    
}

bool parse_bool(char* s){//parse bool basicamente pega a string true ou false e converte num valor booleano

    if(s[0] == 'f' || s[0] == 'F'){return false;}//se a primeira letra comeca com f entao e false
    else return true; 
}
//=========== FIM DAS FUNCOES AUXILIARES DO PARSE RESTAURANTE e inicio do FORMATAR RESTAURANTE =================

void formatar_restaurante(Restaurante* r, char* buffer) {

    // Auxiliares para transformar estruturas de Data e Hora em texto
    char b_abertura[10], b_fechamento[10], b_data[15];
    
    // Chama os métodos de conversão que projetamos anteriormente
    formatar_hora(&(r->horario_abertura), b_abertura);
    formatar_hora(&(r->horario_fechamento), b_fechamento);
    formatar_data(&(r->data_abertura), b_data);


    // 1. Processamento das cozinhas: Monta a lista no formato [tipo1, tipo2]
    char b_cozinhas[500] = "["; 
    for (int i = 0; i < r->n_tipos_de_cozinha; i++) {
        
        // Concatena o nome da cozinha atual ao buffer de cozinhas
        sprintf(b_cozinhas, "%s%s", b_cozinhas, r->tipos_de_cozinha[i]);
        
        // Se não for o último item, adiciona a vírgula e o espaço
        if (i < r->n_tipos_de_cozinha - 1) {
            sprintf(b_cozinhas, "%s,", b_cozinhas);
        }
    }
    sprintf(b_cozinhas, "%s]", b_cozinhas); // Fecha o colchete da lista



    // 2. Processamento do Preço: Converte o nível (int) em símbolos de cifrão
    char b_preco[20] = "";
    for (int i = 0; i < r->faixa_preco; i++) {
        sprintf(b_preco, "%s$", b_preco);
    }

    // 3. Montagem Final: Une todos os campos no formato de saída padrão do Verde
    // O uso de ## como separador e %.1f para avaliação segue o enunciado do TP2
    sprintf(buffer, "[%d ## %s ## %s ## %d ## %.1f ## %s ## %s ## %s-%s ## %s ## %s]",
            r->id, 
            r->nome, 
            r->cidade, 
            r->capacidade, 
            r->avaliacao,
            b_cozinhas, 
            b_preco, 
            b_abertura, 
            b_fechamento, 
            b_data,
            r->aberto ? "true" : "false");
}

//=============== FIM DA CLASSE RESTAURANTE e INICIO COLECAO RESTAURANTE ===============================



void ler_csv_colecao(Colecao_restaurantes* colecao, char* path){

    FILE* arquivo = fopen(path, "r"); 

    if(arquivo == NULL){
        printf("Erro ao abrir arquivo\n");
        return;
    }

    colecao->restaurantes = (Restaurante**)malloc(1000 * sizeof(Restaurante*)); //crio o array de arrays colecao restaurante
    colecao->tamanho = 0;
    

    char linha[500]; //buffer para guardar linha

    //pula cabecalho
    fgets(linha,sizeof(linha),arquivo); 

  
    while(fgets(linha,sizeof(linha),arquivo) != NULL){//enquanto nao chegar no fim do arquivo,vou lendo as linhas

        for(int i = 0; linha[i] != '\0';i++){ //loop para tirar um eventual /n no final da string
            if(linha[i] == '\n' || linha[i] == '\r'){
                linha[i] = '\0'; //substituo o \n pelo fim da string
            }
        }

        Restaurante* novo = parse_restaurante(linha); 
        colecao->restaurantes[colecao->tamanho] = novo; 

        colecao->tamanho++;
    }//ate aqui preenchi o array de restaurantes com todos os restaurantes

}
Colecao_restaurantes* ler_csv() {//essa funcao vai chamar a de cima

    Colecao_restaurantes* c = (Colecao_restaurantes*) malloc(sizeof(Colecao_restaurantes));//crio um nova colecao restaurantes

    ler_csv_colecao(c, "/tmp/restaurantes.csv"); //chamo a de cima com os parametros especificados
    return c;
}




//VARIAVEIS GLOBAIS PARA CRIAR O ARQUIVO LOG =====================

 int num_comparacoes = 0; 
 char* matricula = "1066294"; 

//============================= funcao de ordenacao por Selecao =====================================

 void ordenar_selecao(Restaurante** lista, int tam_atual){


    for(int i = 0; i < tam_atual - 1;i++){

        int indice_menor = i;

        for(int j = i + 1; j < tam_atual; j++){

            if(strcmp(lista[j]->nome, lista[indice_menor]->nome) < 0){indice_menor = j;}
        }

        //faco o SWAP do menor encontrado com a posicao i atual
        Restaurante* tmp = lista[i];
        lista[i] = lista[indice_menor];
        lista[indice_menor] = tmp; 

    }
 }

 //========================== NOVA FUNCAO PESQUISA_BINARIA ==================================

 bool pesquisa_binaria(Restaurante** lista, char* nome, int esq, int dir){

    if(esq > dir){ //caso base onde esq passou a dir

        return false;
    }

    int pivo = (esq + dir) / 2; //o pivo da pesquisa binaria fica no meio dos elementos buscados

    num_comparacoes++;

    int resp = strcmp(nome,lista[pivo]->nome);//chamamos strcmp para comparar o nome do restaurante do pivo com o nome buscado

    if(resp == 0){
        return true; //encontrou!!

    }else if(resp > 0){
        return pesquisa_binaria(lista, nome,pivo + 1,dir); //caso onde o nome e maior e buscamos apenas a direita do pivo

    }else{
        return pesquisa_binaria(lista, nome,esq, pivo - 1); //caso onde o nome buscado e menor e buscamos a esquerda do pivo
    }


 }



//Criacao do arquivo Log ==================================

void criar_log(double tempo){

    char nome_arquivo[50];
    sprintf(nome_arquivo,"%s_binaria.txt", matricula); //vou dar sprintf para printar o nome do arquivo na string que criei

    FILE* arq = fopen(nome_arquivo, "w"); //crio e abro um novo arquivo com o nome da string para escrever

    if(arq != NULL){//printo no arquivo as informacoes

        fprintf(arq, "%s\t%d\t%.6f", matricula,num_comparacoes,tempo);

        fclose(arq); 

    } else {
        printf("Erro ao criar o arquivo de log.\n");
    }

}


//================================ FUNCAO MAIN =========================================================


int main (){


    Colecao_restaurantes* colecao = ler_csv(); //as funcoes de cima fazem todo o trabalho, e retornam o ponteiro para colecao

    int tam_max = colecao->tamanho; 
    Restaurante** lista_para_ordenar = (Restaurante**) malloc(tam_max * sizeof(Restaurante*)); //######### novo - vou criar um array de restaurantes
    int tam_atual = 0; 

    int id_buscado; 
    scanf("%d", &id_buscado);

    //==================== LEITURA DA PRIMEIRA ENTRADA ======================
    while(id_buscado != -1) { //vou ler as entradas e enquanto a entrada nao for -1 continuo

        int i = 0; //i vai ser o indice do restaurante no array de restaurantes que quero
        
        while(i < colecao->tamanho && id_buscado != colecao->restaurantes[i]->id){i++;}//vou chegar ao indice do restaurante com id

        if(i < colecao->tamanho){
            lista_para_ordenar[tam_atual++] = colecao->restaurantes[i]; //vou preenchendo o array de restaurantes
        }

        scanf("%d", &id_buscado);//leio o prox id buscado
    }     

    //===== ###### ate aqui criei o array de restaurantes ========
    //==================== Agora vou ordenar os restaurantes da lista ==================


    ordenar_selecao(lista_para_ordenar, tam_atual); //vou chamar a funcao para ordenar selecao


    //===================== LEITURA DA SEGUNDA ENTRADA ========================

    char buffer[200];
 
    clock_t inicio = clock(); //inicio a contagem de tempo das pesquisas

    // O espaço no " %[^\n]" é vital para limpar o buffer do scanf anterior
    while(scanf(" %[^\n]",buffer) == 1 && strcmp(buffer,"FIM") != 0){ //enquanto nao receber FIM
        
        int len = strlen(buffer);
        if(len > 0 && buffer[len-1] == '\r') buffer[len-1] = '\0';//limpa um possivel \r


        if(pesquisa_binaria(lista_para_ordenar, buffer, 0, tam_atual -1)){printf("SIM\n");} //vou chamar a pesquisa binaria para ver se o buffer esta na lista ordenada
        else{printf("NAO\n");}
  
    }

    clock_t fim = clock();
    double tempo_total = ((double) fim - inicio) / CLOCKS_PER_SEC; 

    criar_log(tempo_total); //chamo a funcao para criarLog

    //======================== FREE dos malloc final ====================
    for (int k = 0; k < colecao->tamanho; k++) {

        // Libera as strings de dentro de cada restaurante (nome, cidade, cozinhas...)
        free(colecao->restaurantes[k]->nome);
        free(colecao->restaurantes[k]->cidade);
        for(int l = 0; l < colecao->restaurantes[k]->n_tipos_de_cozinha; l++) {
            free(colecao->restaurantes[k]->tipos_de_cozinha[l]);
        }
        free(colecao->restaurantes[k]->tipos_de_cozinha);
        free(colecao->restaurantes[k]); // Libera a struct do restaurante
    }
    free(colecao->restaurantes); // Libera o array de ponteiros
    free(colecao); // Libera a caixa da coleção


    return 0; 
}