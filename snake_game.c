#include <stdio.h>
#include <stdlib.h>
#include <windows.h>	// clear console and Sleep() function
#include <conio.h>		// get user inputs
#include <time.h>

int width = 40;
int height = 20;	// In order to build a square, it's way much better setting height as half of width.
int player_position;
int fruit_x_position;
int fruit_y_position;
int player_x_position;
int player_y_position;
int player_input = 0;
int player[50];
int player_lenght = 0;
int gameover = 0;

void draw()
{
	char screen[height][width];
	
	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			if (!i || i == height - 1 || !j || j == width - 1)
				screen[i][j] = '#';
			else 
				screen[i][j] = ' ';
				
			screen[fruit_y_position][fruit_x_position] = '*';
			screen[player_y_position][player_x_position] = player[0];
			
			printf("%c", screen[i][j]);
		}
		printf("\n");
	}
	
	// It's used rather than system("cls") in order to prevent flicking.
	COORD coord = {0, 0};
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
} 

void move()
{
	if (_kbhit()) player_input = _getch();	// Just update player_input if any key is pressed.
	
	switch (player_input) {
		case 77: player_x_position++; break;	// Right
		case 75: player_x_position--; break;	// Left
		case 72: player_y_position--; break;	// Up
		case 80: player_y_position++; break;	// Down
	}
	
	// If player hits the walls
	if (player_x_position < 1 || player_x_position > width - 2 || player_y_position < 1 || player_y_position > height - 2)
		gameover = 1;
		
	// If player hits fruit
	if (player_x_position == fruit_x_position && player_y_position == fruit_y_position)
	{
		fruit_x_position = (rand() % (width - 2)) + 1;
		fruit_y_position = (rand() % (height - 2)) + 1;
		player_lenght++;
	}
}

void start()
{	
	srand(time(NULL));

	fruit_x_position 	= (rand() % (width - 2)) + 1;
	fruit_y_position 	= (rand() % (height - 2)) + 1;
	player_x_position 	= width / 2;
	player_y_position 	= height / 2;
	player[0] 			= 'O';
}

void update()
{
	draw();
	move();
}

int main()
{	
	start();
	
	while (!gameover) 
	{
		update();
		Sleep(60);
	}
	
	return 0;
}
