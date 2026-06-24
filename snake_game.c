#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <conio.h>
#include <time.h>

typedef struct {
	int x, y;
} coord;

coord fruta, *cobra_coord;
int altura = 20, largura = 40, tamanho_cobra = 1, gameover = 0, input;
char *tela = NULL, *cobra_corpo;

void limpar_terminal() {
	COORD coord = {0, 0};
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void calcular_posicao_fruta() {
	fruta.x = (rand() % (largura - 2)) + 1;
	fruta.y = (rand() % (altura - 2)) + 1;
}

void start() {
	tela = (char *)calloc(altura * largura, sizeof(char));
	if (!tela) exit(1);
	
	cobra_coord = (coord *)calloc(tamanho_cobra, sizeof(coord));
	if (!cobra_coord) exit(1);
	
	cobra_corpo = (char *)calloc(tamanho_cobra, sizeof(char));
	if (!cobra_corpo) exit(1);
	
	cobra_corpo[0] = 'O';
	cobra_coord[0].x = cobra_coord[0].y = 5;
	
	calcular_posicao_fruta();
	
	// Desenhando cenário
	for (int i = 0; i < altura; i++)
		for (int j = 0; j < largura; j++) {
			if (!i || i == altura - 1 || !j || j == largura - 1)
				*(tela + i * largura + j) = '#';
			else *(tela + i * largura + j) = ' ';
		}
}

void update() {
	// Renderizar cenário
	for (int i = 0; i < altura; i++) {
		for (int j = 0; j < largura; j++)
			printf("%c", *(tela + i * largura + j));
		printf("\n");
	}
	
	// Renderizar fruta
	*(tela + fruta.y * largura + fruta.x) = '*';
	
	// Renderizar jogador
	for (int i = 0; i < tamanho_cobra; i++)
		*(tela + cobra_coord[i].y * largura + cobra_coord[i].x) = 'O';
		
	// Mover jogador
	if(_kbhit())
		input = _getch();
		
	switch (input) {
		case 77: {	// Direita
			int pos_anterior = cobra_coord[tamanho_cobra - 1].y * largura + cobra_coord[tamanho_cobra - 1].x;
			for (int i = tamanho_cobra - 1; i >= 0; i--) {
				if (i == 0) cobra_coord[i].x++;
				else {
					cobra_coord[i] = cobra_coord[i - 1];
				}
			}
			*(tela + pos_anterior) = ' ';
			break;
		}
		
		case 75: {	// Esquerda
		
			break;
		}
	
		case 72: {	// Cima
		
			break;
		}
		
		case 80: {	// Baixo
				
			break;
		}
	}
	
	limpar_terminal();
}

int main() {
	start();
	while (!gameover) {
		update();
		Sleep(60);
	}
}
