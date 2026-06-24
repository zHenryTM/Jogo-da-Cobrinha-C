#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <conio.h>
#include <time.h>

typedef struct {
	int x, y;
} coord;

coord fruta, *cobra_coord;
int altura = 20, largura = 40, tamanho_cobra = 1, gameover = 0, input, pontuacao = 0;
char *tela = NULL;

void limpar_terminal() {
	COORD coord = {0, 0};
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void calcular_posicao_fruta() {
	fruta.x = (rand() % (largura - 2)) + 1;
	fruta.y = (rand() % (altura - 2)) + 1;
}

void desenhar_cenario() {
	for (int i = 0; i < altura; i++)
		for (int j = 0; j < largura; j++) {
			if (!i || i == altura - 1 || !j || j == largura - 1)
				*(tela + i * largura + j) = '#';
			else *(tela + i * largura + j) = ' ';
		}
}

void start() {
	srand(time(NULL));	
	
	tela = (char *)calloc(altura * largura, sizeof(char));
	if (!tela) exit(1);
	
	cobra_coord = (coord *)calloc(tamanho_cobra, sizeof(coord));
	if (!cobra_coord) exit(1);

	cobra_coord[0].x = cobra_coord[0].y = 5;
	
	calcular_posicao_fruta();
}

void update() {
	printf("Score: %d\n\n", pontuacao);
	
	desenhar_cenario();
	
	// Desenhar fruta
	*(tela + fruta.y * largura + fruta.x) = '*';
	
	// Desenhar jogador
	for (int i = 0; i < tamanho_cobra; i++)
		*(tela + cobra_coord[i].y * largura + cobra_coord[i].x) = 'O';
		
	// Renderizar cenário
	for (int i = 0; i < altura; i++) {
		for (int j = 0; j < largura; j++)
			printf("%c", *(tela + i * largura + j));
		printf("\n");
	}
		
	// Mover jogador
	if(_kbhit())
		input = _getch();
				
	switch (input) {
		case 77: {	// Direita
			for (int i = tamanho_cobra - 1; i > 0; i--)
				cobra_coord[i] = cobra_coord[i - 1];
			cobra_coord[0].x++;
			break;
		}
		
		case 75: {	// Esquerda
			for (int i = tamanho_cobra - 1; i > 0; i--)
				cobra_coord[i] = cobra_coord[i - 1];
			cobra_coord[0].x--;
			break;
		}
	
		case 72: {	// Cima
			for (int i = tamanho_cobra - 1; i > 0; i--)
				cobra_coord[i] = cobra_coord[i - 1];
			cobra_coord[0].y--;
			break;
		}
		
		case 80: {	// Baixo
			for (int i = tamanho_cobra - 1; i > 0; i--)
				cobra_coord[i] = cobra_coord[i - 1];
			cobra_coord[0].y++;
			break;
		}
	}
	
	// Colisão com borda
	if (cobra_coord[0].x <= 0 || cobra_coord[0].x >= largura - 1 || cobra_coord[0].y <= 0 || cobra_coord[0].y >= altura - 1)
    	gameover = 1;
		
	// Colisão com fruta
	if (cobra_coord[0].x == fruta.x && cobra_coord[0].y == fruta.y) {
		tamanho_cobra++;
		pontuacao += 5;
		
		cobra_coord = (coord *)realloc(cobra_coord, tamanho_cobra * sizeof(coord));
		if (!cobra_coord) exit(1);
		
		// O espaço do vetor aumentou. Então, tenho que preencher esse espaço com uma struct de coordenadas para que os laços
		// não iterem em lixo de memória ou índices inválidos. Para ser mais rápido, estou copiando a struct do índice anterior
		// ao novo e subtraindo uma unidade de cada eixo.
		cobra_coord[tamanho_cobra - 1].x = cobra_coord[tamanho_cobra - 2].x - 1;
		cobra_coord[tamanho_cobra - 1].y = cobra_coord[tamanho_cobra - 2].y - 1;
		
		calcular_posicao_fruta();	
	}
	
	// Colisão com o próprio corpo
	for (int i = 1; i < tamanho_cobra; i++)
		if (cobra_coord[0].x == cobra_coord[i].x && cobra_coord[0].y == cobra_coord[i].y)
			gameover = 1;
	
	limpar_terminal();
}

int main() {
	start();
	while (!gameover) {
		update();
		Sleep(60);
	}
}
