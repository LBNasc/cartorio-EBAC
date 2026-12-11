#include <stdio.h>  // biblioteca de comunicação com o usuário
#include <stdlib.h> // biblioteca de alocação de espaço em memória
#include <locale.h> // biblioteca de alocação de texto por região
#include <string.h> // biblioteca responsável por cuidar das strings

// Função auxiliar para limpar o ENTER (e sobras) do teclado após usar scanf
void limparBuffer()
{
	int c;
	while ((c = getchar()) != '\n' && c != EOF);
}

// --- FUNÇÃO DE REGISTRO ---
void registro()
{
	// Início criação de variáveis/strings
	char arquivo[40];
	char cpf[40];
	char nome[40];
	char sobrenome[40];
	char cargo[40];
	// Final da criação de variáveis

	printf("Digite o CPF a ser cadastrado: "); // coletando informações do usuário
	fgets(cpf, sizeof(cpf), stdin);
	cpf[strcspn(cpf, "\n")] = '\0'; // remove a quebra de linha do final

	strcpy(arquivo, cpf); // responsável por copiar o valor da string

	printf("Digite o nome a ser cadastrado: ");
	fgets(nome, sizeof(nome), stdin);
	nome[strcspn(nome, "\n")] = '\0';

	printf("Digite o sobrenome a ser cadastrado: ");
	fgets(sobrenome, sizeof(sobrenome), stdin);
	sobrenome[strcspn(sobrenome, "\n")] = '\0';

	printf("Digite o cargo a ser cadastrado: ");
	fgets(cargo, sizeof(cargo), stdin);
	cargo[strcspn(cargo, "\n")] = '\0';

	FILE *file = fopen(arquivo, "w"); // cria o arquivo; "w" = escrever (Write)
	if (file == NULL)
	{
		printf("\nErro ao criar o arquivo!\n\n");
		system("pause");
		return;
	}

	// Salva os dados no arquivo de forma organizada
	fprintf(file, "CPF: %s\n", cpf);
	fprintf(file, "Nome: %s %s\n", nome, sobrenome);
	fprintf(file, "Cargo: %s\n", cargo);
	fclose(file); // fecha o arquivo

	printf("\nCadastro realizado com sucesso!\n\n");
	system("pause"); // aguardando comando
}

// --- FUNÇÃO DE CONSULTA ---
void consulta()
{
	// Início criação de variáveis/strings
	char cpf[40];
	char conteudo[200];
	// Final da criação de variáveis

	printf("Digite o CPF a ser consultado: ");
	fgets(cpf, sizeof(cpf), stdin);
	cpf[strcspn(cpf, "\n")] = '\0';

	FILE *file = fopen(cpf, "r"); // "r" significa ler (Read)

	if (file == NULL)
	{
		printf("\nNão foi possível abrir o arquivo, não localizado.\n\n");
	}
	else
	{
		printf("\nEssas são as informações do usuário:\n\n");
		while (fgets(conteudo, sizeof(conteudo), file) != NULL)
		{
			printf("%s", conteudo);
		}
		printf("\n");
		fclose(file); // fecha o arquivo após a leitura
	}

	system("pause");
}

// --- FUNÇÃO DE DELETAR ---
void delet()
{
	char cpf[40];

	printf("Digite o CPF a ser deletado: ");
	fgets(cpf, sizeof(cpf), stdin);
	cpf[strcspn(cpf, "\n")] = '\0';

	if (remove(cpf) == 0)
	{
		printf("\nUsuário deletado com sucesso!\n\n");
	}
	else
	{
		printf("\nO usuário não se encontra no sistema!\n\n");
	}

	system("pause");
}

int main()
{
	int opcao = 0;               // definindo as variáveis
	char senhadigitada[10] = ""; // definindo espaço para a senha
	int comparacao;

	setlocale(LC_ALL, "Portuguese"); // definindo a linguagem

	printf("### Cartório da EBAC ###\n\n"); // início página de login
	printf("Login de Administrador!\n\nDigite sua senha: ");
	scanf("%9s", senhadigitada); // %9s evita estouro do limite de 10 caracteres
	limparBuffer();              // limpa o ENTER que sobrou do scanf

	comparacao = strcmp(senhadigitada, "admin"); // compara a senha digitada com "admin"

	if (comparacao == 0)
	{
		while (1)
		{
			system("cls"); // responsável por limpar a tela

			printf("### Cartório da EBAC ###\n\n"); // início do menu
			printf("Escolha a opção desejada do menu:\n\n");
			printf("\t 1 - Registrar nomes\n");
			printf("\t 2 - Consultar os nomes\n");
			printf("\t 3 - Deletar os nomes\n");
			printf("\t 4 - Sair do sistema\n\n");
			printf("Opção: "); // fim do menu

			if (scanf("%d", &opcao) != 1) // evita loop infinito se digitar letras
			{
				opcao = 0;
			}
			limparBuffer(); // limpa o ENTER antes de chamar as funções com fgets

			system("cls"); // limpar a tela

			switch (opcao)
			{
				case 1:
					registro(); // chamada de função
					break;

				case 2:
					consulta(); // chamada de função
					break;

				case 3:
					delet(); // chamada de função
					break;

				case 4:
					printf("\n\tObrigado por utilizar o sistema!\n\n");
					system("pause");
					return 0; // encerra o programa

				default:
					printf("\tOpção não disponível!\n\n");
					system("pause");
					break; // fim da seleção de escolha
			}
		}
	}
	else
	{
		printf("\nSenha incorreta!\n\n");
		system("pause");
	}

	return 0;
}