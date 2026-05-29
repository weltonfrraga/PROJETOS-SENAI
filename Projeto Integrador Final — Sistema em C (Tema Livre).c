#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct{
	int codigo;
	char nome[100];
	float preco;
	char categoria[30];
	int ativo;
	int quantidade;
} Loja;

Loja produtos[100];
int total = 0;

void carregarArquivo(){
	FILE *arquivo = fopen("produtos.txt", "r");
	if(arquivo == NULL){
		return;
	}
	total = 0;
	while(fscanf(arquivo, "%d|%99[^|]|%f|%29[^|]|%d|%d",
	&produtos[total].codigo,
	produtos[total].nome,
	&produtos[total].preco,
	produtos[total].categoria,
	&produtos[total].ativo,
	&produtos[total].quantidade) == 6) {
		total++;
	}
	fclose(arquivo);
}

void salvarArquivo(){
	int i;
	FILE *arquivo = fopen("produtos.txt", "w");
	if(arquivo == NULL){
		return;
	}
	for(i = 0; i < total; i++){
		fprintf(arquivo, "%d|%s|%f|%s|%d|%d\n",
		produtos[i].codigo,
		produtos[i].nome,
		produtos[i].preco,
		produtos[i].categoria,
		produtos[i].ativo,
		produtos[i].quantidade);
	}
	fclose(arquivo);
}

void cadastrarProduto(){
	carregarArquivo();
	int i, codigoExiste;
	if(total >= 100){
		printf("Limite atingido\n");
		return;
	}
	Loja p;
	printf("\n=== CADASTRAR PRODUTOS ===\n");
	do{
		
	codigoExiste = 0;
	
	printf("Digite o codigo do produto:\n");
	scanf("%i", &p.codigo);
	
	 if(p.codigo < 0){
        printf("Codigo invalido!\n");
        codigoExiste = 1;
        continue;
    }
    
	for(i = 0; i < total; i++){
    if(produtos[i].codigo == p.codigo){
        printf("Codigo ja existente!\n");
        codigoExiste = 1;
    }
  }
} while(codigoExiste);
	printf("Digite o seu nome:\n");
	getchar();
	fgets(p.nome, 100, stdin);
	p.nome[strcspn(p.nome, "\n")] = 0;
	do{
	printf("Informe o seu preco:\n");
	scanf("%f", &p.preco);
	if(p.preco < 0){
        printf("Preco invalido!\n");
    }
    
   } while(p.preco < 0);
	printf("Digite a sua categoria:\n");
	getchar();
	fgets(p.categoria, 30, stdin);
	p.categoria[strcspn(p.categoria, "\n")] = 0;
	do{
    printf("1 - Disponivel\n");
    printf("0 - Indisponivel\n");
    printf("Opcao: ");
    scanf("%d", &p.ativo);

    if(p.ativo != 0 && p.ativo != 1){
        printf("Opcao invalida!\n");
    }

    } while(p.ativo != 0 && p.ativo != 1);
    do{
	printf("Digite a sua quantidade:\n");
	scanf("%i", &p.quantidade);
	if(p.quantidade < 0){
        printf("Quantidade invalida!\n");
    }
    
} while(p.quantidade < 0);
	produtos[total++] = p;
	salvarArquivo();
	printf("Produto cadastrado com sucesso!\n");
}

void listarProdutos(){
	carregarArquivo();
	printf("\n=== LISTAR PRODUTOS ===\n");
	int i;
	if(total == 0){
		printf("Nenhum produto cadastrado\n");
		return;
	}
	for(i = 0; i < total; i++){
		printf("\n===== Produto %i =====\n", i+1);
		printf("\nCodigo: %i", produtos[i].codigo);
		printf("\nNome: %s", produtos[i].nome);
		printf("\nPreco: %.2f", produtos[i].preco);
		printf("\nCategoria: %s", produtos[i].categoria);
		printf("\nStatus: ");
		if(produtos[i].ativo == 1){
			printf("Disponivel");
		} else if(produtos[i].ativo == 0){
			printf("Indisponivel");
		} else{
			printf("\nInvalido");
		}
		printf("\nQuantidade: %i\n", produtos[i].quantidade);
	}
}

void buscarCodigo(){
	carregarArquivo();
	int i;
	int codigo;
	printf("Digite o codigo do produto que deseja encontrar\n");
	scanf("%i", &codigo);
	for(i = 0; i < total; i++){
		if(produtos[i].codigo == codigo){
			printf("Encontrado:\n");
			printf("Numero do codigo: %i\n", produtos[i].codigo);
			printf("Preco: R$%.2f\n", produtos[i].preco);
			printf("Categoria: %s\n", produtos[i].categoria);
			printf("Nome: %s\n", produtos[i].nome);
			printf("Quantidade: %i\n", produtos[i].quantidade);
			return;
		}
	}
	printf("Codigo nao encontrado\n");
}

void buscarNome(){
	carregarArquivo();
	int i;
	char nome[100];
	printf("Digite o nome do produto que deseja encontrar\n");
	getchar();
	fgets(nome,100,stdin);
    nome[strcspn(nome,"\n")] = 0;
	for(i = 0; i < total; i++){
		if(strcmp(produtos[i].nome, nome) == 0){
			printf("Encontrado:\n");
			printf("%s - %s\n", produtos[i].nome, produtos[i].categoria);
			return;
		}
	}
	printf("Nome nao encontrado\n");
}

void buscarPreco(){
	carregarArquivo();
	int i;
	float preco;
	printf("Digite o preco do produto que deseja saber\n");
	scanf("%f", &preco);
	for(i = 0; i < total; i++){
		if(produtos[i].preco == preco){
			printf("Encontrado:\n");
			printf("%s - R$%.2f\n", produtos[i].nome, produtos[i].preco);
			return;
		}
	}
	printf("Preco nao encontrado\n");
}

void buscarCategoria(){
	carregarArquivo();
	int i, encontrou = 0;
	char categoria[30];
	printf("Digite a categoria do produto que deseja encontrar\n");
	getchar();
	fgets(categoria,30,stdin);
    categoria[strcspn(categoria,"\n")] = 0;
    printf("Encontrado:\n");
	for(i = 0; i < total; i++){
		if(strcmp(produtos[i].categoria, categoria) == 0){
			printf("Categoria do produto: %s\n", produtos[i].categoria);
			printf("Nome: %s\n", produtos[i].nome);
			printf("Quantidade: %i\n", produtos[i].quantidade);
			
			encontrou = 1;
		}
	}
	if(encontrou == 0){
	printf("Categoria nao encontrada\n");	
	}
}

void buscarQuantidade(){
	carregarArquivo();
	int i;
	int quantidade;
	printf("Digite a quantidade do produto\n");
	scanf("%i", &quantidade);
	for(i = 0; i < total; i++){
		if(produtos[i].quantidade == quantidade){
			printf("Encontrado:\n");
			printf("Produto: %s\n", produtos[i].nome);
			printf("Quantidade: %i unidades\n", produtos[i].quantidade);
			return;
		}
	}
	printf("Nao encontrada\n");
}

void exibirStatus(){
	carregarArquivo();
	int i;
	int status;
	do{
	printf("Digite:\n");
	printf("1 - Disponivel\n");
	printf("0 - Indisponivel\n");
	scanf("%i", &status);
	
	 if(status != 0 && status != 1){
        printf("Status invalido!\n");
    }
    
} while(status != 0 && status != 1);

	for(i = 0; i < total; i++){
		if(produtos[i].ativo == status){
			printf("Codigo: %i\n",produtos[i].codigo);
            printf("Nome: %s\n",produtos[i].nome);
            if(produtos[i].ativo == 1){
            	printf("Status: Disponivel\n");
			} else {
				printf("Status: Indisponivel\n");
			}
        }
    }
}

void buscarProduto(){
	int opcaoProduto;
	do{
		printf("\n=== BUSCAR PRODUTOS ===\n");
		printf("O que deseja buscar?\n");
		printf("1 - Codigo\n");
		printf("2 - Nome\n");
		printf("3 - Preco\n");
		printf("4 - Categoria\n");
		printf("5 - Quantidade\n");
		printf("6 - Status\n");
		printf("0 - Voltar\n");
		scanf("%i", &opcaoProduto);
		switch (opcaoProduto){
			case 1: buscarCodigo(); break;
			case 2: buscarNome(); break;
			case 3: buscarPreco(); break;
			case 4: buscarCategoria(); break;
			case 5: buscarQuantidade(); break;
			case 6: exibirStatus(); break;
			case 0: break;
			default: printf("Opcao Invalida\n");
		}
    } while (opcaoProduto != 0);
}

void filtrarCodigo(){
    carregarArquivo();
    int i, min, max, encontrou = 0;
    printf("Digite o codigo minimo: ");
    scanf("%d", &min);
    printf("Digite o codigo maximo: ");
    scanf("%d", &max);
    printf("Produto(s) com codigo entre %d e %d:\n", min, max);
    for(i = 0; i < total; i++){
        if(produtos[i].codigo >= min && produtos[i].codigo <= max){	
            printf("Codigo: %d\n", produtos[i].codigo);
            printf("Nome: %s\n", produtos[i].nome);
            printf("Preco: R$%.2f\n", produtos[i].preco);
            
            encontrou = 1;
        }
    }
    if(encontrou == 0){
    	printf("Nenhum produto encontrado.\n");
  }
}

void filtrarNome(){
    carregarArquivo();
    int i, encontrou = 0;
    char nome[100];
    printf("Digite parte do nome: ");
    getchar();
    fgets(nome, 100, stdin);
    nome[strcspn(nome, "\n")] = 0;
    printf("Produto(s) encontrado(s):\n");
    for(i = 0; i < total; i++){
        if(strstr(produtos[i].nome, nome) != NULL){
            printf("Nome: %s\n", produtos[i].nome);
            printf("Categoria: %s\n", produtos[i].categoria);
            encontrou = 1;
        }
    }
    if(encontrou == 0){
    	printf("Nenhum produto encontrado.\n");
  }
}

void filtrarCategoria(){
    carregarArquivo();
    int i, encontrou = 0;
    char categoria[30];
    printf("Digite parte da categoria: ");
    getchar();
    fgets(categoria, 30, stdin);
    categoria[strcspn(categoria, "\n")] = 0;
    printf("Produto(s) encontrado(s):\n");
    for(i = 0; i < total; i++){
        if(strstr(produtos[i].categoria, categoria) != NULL){
        	printf("Nome: %s\n", produtos[i].nome);
            printf("Categoria: %s\n", produtos[i].categoria);
            printf("Quantidade: %d\n", produtos[i].quantidade);
            encontrou = 1;
        }
    }
    if(encontrou == 0){
    	printf("Nenhum produto encontrado.\n");
  }
}

void filtrarPreco(){
    carregarArquivo();
    int i, encontrou = 0;
    float min, max;
    printf("Preco minimo: ");
    scanf("%f", &min);
    printf("Preco maximo: ");
    scanf("%f", &max);
    printf("Produto(s) com preco entre %.2f e %.2f:\n", min, max);
    for(i = 0; i < total; i++){
        if(produtos[i].preco >= min && produtos[i].preco <= max){
        printf("Nome: %s\n", produtos[i].nome);
        printf("Preco: R$%.2f\n", produtos[i].preco);
            encontrou = 1;
        }
    }
    if(encontrou == 0){
    	printf("Nenhum produto encontrado.\n");
  }
}

void filtrarQuantidade(){
    carregarArquivo();
    int i, min, max, encontrou = 0;
    printf("Quantidade minima: ");
    scanf("%d", &min);
    printf("Quantidade maxima: ");
    scanf("%d", &max);
    printf("Produto(s) com quantidade entre %d e %d:\n", min, max);
    for(i = 0; i < total; i++){
        if(produtos[i].quantidade >= min && produtos[i].quantidade <= max){
        	printf("Nome: %s\n", produtos[i].nome);
            printf("Quantidade: %d\n", produtos[i].quantidade);
            encontrou = 1;
        }
    }
    if(encontrou == 0){
    	printf("Nenhum produto encontrado.\n");
  }
}

void filtrarStatus(){
    carregarArquivo();
    int i, status, encontrou = 0;
    do{
    printf("1 - Disponivel\n");
    printf("0 - Indisponivel\n");
    printf("Opcao: ");
    scanf("%d", &status);
    
    if(status != 0 && status != 1){
        printf("Opcao invalida!\n");
    }
    
} while(status != 0 && status != 1);
    printf("Produto(s) encontrado(s):\n");
    for(i = 0; i < total; i++){
        if(produtos[i].ativo == status){
        	printf("Nome: %s\n", produtos[i].nome);
            printf("Categoria: %s\n", produtos[i].categoria);
            printf("Preco: R$ %.2f\n", produtos[i].preco);
            printf("Quantidade: %d\n", produtos[i].quantidade);
            
            if(produtos[i].ativo == 1){
                printf("Status: Disponivel\n");
            } else {
                printf("Status: Indisponivel\n");
            }
            
            encontrou = 1;
        }
    }
    if(encontrou == 0){
    	printf("Nenhum produto encontrado.\n");
  }
}

void filtrarProdutos(){
    int opcao;
    do{
        printf("\n=== FILTRAR PRODUTOS ===\n");
        printf("O que deseja filtrar?\n");
        printf("1 - Codigo\n");
        printf("2 - Nome\n");
        printf("3 - Categoria\n");
        printf("4 - Preco (intervalo)\n");
        printf("5 - Quantidade (intervalo)\n");
        printf("6 - Status\n");
        printf("0 - Voltar\n");
        printf("Opcao: ");
        scanf("%d", &opcao);
        switch(opcao){
            case 1: filtrarCodigo(); break;
            case 2: filtrarNome(); break;
            case 3: filtrarCategoria(); break;
            case 4: filtrarPreco(); break;
            case 5: filtrarQuantidade(); break;
            case 6: filtrarStatus(); break;
            case 0: break;
            default: printf("Opcao invalida!\n");
        }
    } while(opcao != 0);
}

void ordenarCodigo(){
	carregarArquivo();
	int i;
	int j;
	Loja aux;
	for(i = 0; i < total - 1; i++){
		for(j = i + 1; j < total; j++){
			if(produtos[i].codigo > produtos[j].codigo){
				aux = produtos[i];
				produtos[i] = produtos[j];
				produtos[j] = aux;
			}
		}
	}
	salvarArquivo();
	printf("Ordenacao por codigo concluida!\n");
}

void ordenarNome(){
	carregarArquivo();
	int i;
	int j;
	Loja aux;
	for(i = 0; i < total - 1; i++){
		for(j = i + 1; j < total; j++){
			if(strcmp(produtos[i].nome, produtos[j].nome) > 0){
				aux = produtos[i];
				produtos[i] = produtos[j];
				produtos[j] = aux;
			}
		}
	}
	salvarArquivo();
	printf("Ordenacao por nome concluida!\n");
}

void ordenarPreco(){
	carregarArquivo();
	int i;
	int j;
	Loja aux;
	for(i = 0; i < total - 1; i++){
		for(j = i + 1; j < total; j++){
			if(produtos[i].preco > produtos[j].preco){
				aux = produtos[i];
				produtos[i] = produtos[j];
				produtos[j] = aux;
			}
		}
	}
	salvarArquivo();
	printf("Ordenacao por preco concluida!\n");
}

void ordenarCategoria(){
	carregarArquivo();
	int i;
	int j;
	Loja aux;
	for(i = 0; i < total - 1; i++){
		for(j = i + 1; j < total; j++){
			if(strcmp(produtos[i].categoria, produtos[j].categoria) > 0){
				aux = produtos[i];
				produtos[i] = produtos[j];
				produtos[j] = aux;
			}
		}
	}
	salvarArquivo();
	printf("Ordenacao por categoria concluida!\n");
}

void ordenarQuantidade(){
	carregarArquivo();
	int i;
	int j;
	Loja aux;
	for(i = 0; i < total - 1; i++){
		for(j = i + 1; j < total; j++){
			if(produtos[i].quantidade > produtos[j].quantidade){
				aux = produtos[i];
				produtos[i] = produtos[j];
				produtos[j] = aux;
			}
		}
	}
	salvarArquivo();
	printf("Ordenacao por quantidade concluida!\n");
}

void ordenarProdutos(){
	int ordenarCampo;
	do{
		printf("\n=== ORDENAR PRODUTOS ===\n");
		printf("O que deseja ordenar?\n");
		printf("1 - Codigo\n");
		printf("2 - Nome\n");
		printf("3 - Preco\n");
		printf("4 - Categoria\n");
		printf("5 - Quantidade\n");
		printf("0 - Voltar\n");
		scanf("%i", &ordenarCampo);
		switch (ordenarCampo){
			case 1: ordenarCodigo(); break;
			case 2: ordenarNome(); break;
			case 3: ordenarPreco(); break;
			case 4: ordenarCategoria(); break;
			case 5: ordenarQuantidade(); break;
			case 0: break;
			default: printf("Opcao Invalida\n");
		}
    } while (ordenarCampo != 0);
}

void editarProduto(){
	carregarArquivo();
	int i, j;
	int codigo, codigoExiste, novoCodigo;
	printf("\n=== EDITAR PRODUTOS ===\n");
	printf("Digite o codigo do produto que deseja editar:\n");
	scanf("%i", &codigo);
	for(i = 0; i < total; i++){
		if(produtos[i].codigo == codigo){
			printf("Encontrado!\n");
			do{
				
    			printf("Novo codigo: ");
    			scanf("%d", &novoCodigo);
    			
    			if(novoCodigo < 0){
					printf("Codigo invalido!\n");
					codigoExiste = 1;
					continue;
				}

				codigoExiste = 0;

    			for(j = 0; j < total; j++){

        		if(j != i && produtos[j].codigo == novoCodigo){
            		codigoExiste = 1;
            		printf("Codigo ja existente!\n");
        }
    }

} while(codigoExiste);

				produtos[i].codigo = novoCodigo;
                printf("Novo nome: ");
				getchar();
				fgets(produtos[i].nome, 100, stdin);
				produtos[i].nome[strcspn(produtos[i].nome, "\n")] = 0;
				do{
					printf("Novo preco: ");
					scanf("%f", &produtos[i].preco);

					if(produtos[i].preco < 0){
					printf("Preco invalido!\n");
				}

				} while(produtos[i].preco < 0);
				printf("Nova categoria: ");
				getchar();
				fgets(produtos[i].categoria, 30, stdin);
                produtos[i].categoria[strcspn(produtos[i].categoria, "\n")] = 0;
                do{
				  printf("Novo status (1 - disponivel / 0 - indisponivel): ");
				  scanf("%i", &produtos[i].ativo);

				  if(produtos[i].ativo != 0 && produtos[i].ativo != 1){
				  printf("Status invalido!\n");
				}

			} while(produtos[i].ativo != 0 && produtos[i].ativo != 1);
                do{
					printf("Nova quantidade: ");
					scanf("%i", &produtos[i].quantidade);

					if(produtos[i].quantidade < 0){
					printf("Quantidade invalida!\n");
				}

				} while(produtos[i].quantidade < 0);
				salvarArquivo();
				printf("Produto atualizado com sucesso!\n");
				return;
		}
	}
	printf("Produto nao encontrado\n");
}

void excluirProduto(){
	carregarArquivo();
	int i, j;
	int codigo;
	printf("\n=== EXCLUIR PRODUTOS ===\n");
	printf("Digite o codigo do produto que deseja remover\n");
	scanf("%i", &codigo);
	for(i = 0; i < total; i++){
		if(produtos[i].codigo == codigo){
			for(j = i; j < total-1; j++){
				produtos[j] = produtos[j+1];
			}
			total--;
			salvarArquivo();
			printf("Removido com sucesso\n");
			return;
		}
	}
	printf("Produto nao encontrado\n");
}

void menu(){

    int opcao;

    do{

        printf("\n=============DEPARTAMENTO DE PRODUTOS DE INFORMATICA==================\n");
        
        printf("Bem-Vindo ao sistema de produtos!\n");
        printf("O que deseja fazer hoje?\n");
        printf("1 - Cadastrar Produto\n");
        printf("2 - Listar Produtos\n");
        printf("3 - Buscar Produto\n");
        printf("4 - Filtrar Produtos\n");
        printf("5 - Ordenar Produtos\n");
        printf("6 - Editar Produto\n");
        printf("7 - Excluir Produto\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        switch(opcao){

            case 1:

                cadastrarProduto();
                break;

            case 2:

                listarProdutos();
                break;

            case 3:

                buscarProduto();
                break;

            case 4:
            	
                filtrarProdutos();
                break;

            case 5:

                ordenarProdutos();
                break;

            case 6:

                editarProduto();
                break;

            case 7:

                excluirProduto();
                break;

            case 0:

                printf("Encerrando sistema...\n");
                break;

            default:

                printf("Opcao invalida!\n");
        }

    } while(opcao != 0);
}
int main(int argc, char *argv[]) {
	menu();
}

