#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

//definindo quantidade máxima de usuários.

#define MAX_USUARIO 100

//struct para armazenar atributos de usuário.

typedef struct{
	int id_usuario;
	char nome[100];
	char cpf[100];
	int idade;
}Usuario;

//função para salvar o arquivo em .txt no computador.

void salvarArquivo(Usuario usuarios[], int total){
	FILE *arquivo = fopen("Usuários.txt", "w");
	
	if(arquivo == NULL){
		printf("Erro ao abrir o arquivo para salvar!!\n");
		return;
	}
	
	for(int i = 0;i < total;i++){
		fprintf(arquivo, "%d;%s;%s;%d\n",
				usuarios[i].id_usuario,
				usuarios[i].nome,
				usuarios[i].cpf,
				usuarios[i].idade);
	}
	fclose(arquivo);
}

//função para implementar um time de ordenção de algoritmo chamado insertion sort.
//escolhido pois é uma lista relativamente pequena (100 usuarios totais) colocando em ordem. 

void ordernarInsertionSort(Usuario usuarios[], int total){
for(int i = 1; i <= total - 1;i++){

Usuario chave = usuarios[i];

int j = i -1;

while(j>=0 && usuarios[j].id_usuario > chave.id_usuario){

usuarios[j + 1] = usuarios[j];

j--;

  }

usuarios[j + 1] = chave;

 }

}

//função para incluir um usuario no sistema, utilizando a struct em array para posicionar no vetor e ponteiro para modificar
//o valor dentro do endereço de memoria da variavel "total".

void incluirUsuario(Usuario usuarios[], int *total){

	if(*total >= MAX_USUARIO){
		printf("Capacidade máxima atingida\n");
		return;
}

int novo_id;



if(*total == 0){
	novo_id = 1;
 }
 else{
	 novo_id = usuarios[*total - 1].id_usuario + 1;
 }
 
 

usuarios[*total].id_usuario = novo_id;

printf("Digite o nome do usuário: ");

    scanf(" %[^\n]", usuarios[*total].nome); 

    printf("Digite o CPF do usuário: ");

    scanf(" %[^\n]", usuarios[*total].cpf); 

    printf("Digite a idade do usuário: ");

    scanf(" %d", &usuarios[*total].idade); 

    (*total)++; 

    ordernarInsertionSort(usuarios, *total);

    printf("Usuário cadastrado e ordenado com sucesso!\n");
    salvarArquivo(usuarios, *total);

}

//implementação da busca binária para facilitar e agilizar o processo de busca, partido a quantidade de registros totais ao meio
//e diminuindo a quantidade de buscas.

int buscaBinaria(Usuario usuarios[],int total, int id_busca){

int inicio = 0;

int fim = total -1;


while(inicio <= fim){

int meio = (inicio + fim)/2;


	if(usuarios[meio].id_usuario == id_busca)

		return meio;

	if(usuarios[meio].id_usuario < id_busca)

		inicio = meio + 1;

	else
		fim = meio -1;

 }

return -1;
}

//funlçao para consulta de usuario, chamando a busca binaria, e utilizando de uma variavel de busca de IDs (que sao gerados automaticamente)
//somando +1 no usuario_id ao criar o usuario. 

void consultarUsuario(Usuario usuarios[], int total){

int id_busca;

printf("Digite o ID do usuário desejado: \n");

scanf(" %d", &id_busca);


int posicao = buscaBinaria(usuarios, total, id_busca);

	if(posicao == -1)

		printf("Usuário não encontrado no sistema\n");

	else{

		printf("ID: %d\n",usuarios[posicao].id_usuario);
	
		printf("Nome: %s\n",usuarios[posicao].nome);
	
		printf("CPF: %s\n",usuarios[posicao].cpf);
	
		printf("Idade: %d\n",usuarios[posicao].idade);

 }
}

//função de alterar registro, pegando o vetor e a variavel total e chamando a busca binaria para novamente buscar o id do usuario
// que voce deseja alterar e sobreescrevendo as variaveis da struct sem alterar a primary key. 


void alterarRegistro(Usuario usuarios[], int total){
	int id_busca;
	printf("Digite o ID do usuário que você deseja alterar: \n");
	scanf(" %d", &id_busca);
	
	int posicao = buscaBinaria(usuarios, total, id_busca);
	
	if(posicao == -1)
		printf("Usuário não encontrado no sistema\n");
	
	else{
		printf("Usuário atual: %s\n", usuarios[posicao].nome);
		
		printf("Digite o nome do novo usuário: \n");
		scanf(" %[^\n]", usuarios[posicao].nome);
		
		printf("Digite o CPF do novo usuário: \n");
		scanf(" %[^\n]", usuarios[posicao].cpf);
		
		
		printf("Digite a idade do novo usuário: \n");
		scanf(" %d", &usuarios[posicao].idade);
		
		printf("Registro atualizado com sucesso!!\n");
	}
	salvarArquivo(usuarios, total);
}

//função de excluir registro, pegando o vetor, e alterando o valor de memoria utilizando ponteiro

//supondo que tenha 3 registros (id 1, id 2, id 3) e excluido o registro de id 2, o id 3 diminui um valor no indice do vetor

// se tornando o registro de indice 1, e o proximo registro sobreescrevendo o registro de indice 2.

void excluirRegistro(Usuario usuarios[], int *total){
	   int id_busca;
	   
	   printf("Digite o ID do usuário que você deseja excluir: ");
	   scanf("%d", &id_busca);
	   
	   int posicao = buscaBinaria(usuarios, *total, id_busca);
	   
	   if(posicao == -1){
		   printf("Usuário não encontrado!!\n");
		   return;
	   }	
	   else{
		   for(int i = posicao;i<*total -1;i++){
			   usuarios[i] = usuarios[i + 1];
		   }
	   }
	   (*total)--;
	   printf("Usuário excluído com sucesso!!\n");
	   salvarArquivo(usuarios, *total);
}

// função de carregar o arquivo em .txt, que funciona em conjunto com salvarArquivo.

void carregarArquivo(Usuario usuarios[], int *total){
	FILE *arquivo = fopen("Usuários.txt","r");
	
	if(arquivo == NULL){
		return;
	}
	int k = 0;
	
	while(fscanf(arquivo, "%d;", &usuarios[k].id_usuario) != EOF){
		fscanf(arquivo, "%[^;];", usuarios[k].nome);
		
		fscanf(arquivo, "%[^;];", usuarios[k].cpf);
		
		fscanf(arquivo, "%d", &usuarios[k].idade);
		
		k++;
	}
	*total = k;
	fclose(arquivo);
}

//função para listar o usuarios presentes, passando por um for para percorrer a lista de usuarios, caso nao tenha nenhum usuario
//(total = 0) uma mensagem de nao há usuarios cadastrados é emitida.

void listarUsuario(Usuario usuarios[], int total){

if (total == 0)

printf("Não há usuários cadastrados.\n");

else{

printf("==========Lista de Usuários==========\n");

for(int i = 0; i < total;i++){

printf("ID: %d | Nome: %s | CPF: %s |Idade: %.d\n",usuarios[i].id_usuario, usuarios[i].nome, usuarios[i].cpf, usuarios[i].idade);

	}

  }

}

//função para printar o menu, deixando a função main mais enxuta.

void menu(){

printf("==========MENU==========\n");
printf("1. Incluir usuário\n");
printf("2. Alterar usuário\n");
printf("3. Excluir usuário\n");
printf("4. Consultar usuário\n");
printf("5. Listar usuários\n");
printf("6. Encerrar sistema\n");
printf("========================\n");


}


//função main com o a declaração da variavel da struct, o total, a variavel opção para o switc case do menu, a função de carregar arquivo
// para na hora de abertura do programa ele manter os registros, e as chamadas de funções

int main(){

setlocale(LC_ALL, "");

Usuario listaUsuario[MAX_USUARIO];


int totalUsuario = 0;
carregarArquivo(listaUsuario, &totalUsuario);

int opcao;


do{
	menu();
	
	printf("Digite uma opção: ");
	scanf("%d", &opcao);


	switch(opcao){

		case 1:
			printf("Incluindo registro...\n");
			incluirUsuario(listaUsuario, &totalUsuario);
			break;
	
		case 2:
			printf("Alterando registro...\n");
			alterarRegistro(listaUsuario, totalUsuario);
		break;
			
		case 3:
			printf("Excluindo registro...\n");
			excluirRegistro(listaUsuario, &totalUsuario);
			break;
			
		case 4:
		printf("Consultando registro...\n");
		consultarUsuario(listaUsuario, totalUsuario);
		break;
			
		case 5:
			printf("Listando registros...\n");
			listarUsuario(listaUsuario,totalUsuario);
			break;
		case 6:
			printf("Encerrando sistema...\n");
			return 0;
			break;
		default:
			printf("Digite uma opção válida!!!\n");
			
			}
			
	}	
		while(opcao != 6);
} 