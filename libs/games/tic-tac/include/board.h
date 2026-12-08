#pragma once

#define SIZE 3

#define EMPTY_CHAR '#'


typedef struct Position {
	int i;
	int j;
} POSITION, *PPOSITION;

int check_range(int i, int size);

int is_cell_empty(char m[SIZE][SIZE], int i, int j, char empty_char);

void print_board(char m[][SIZE], int size);

int check_position(char m[SIZE][SIZE], int size,  int i, int j, char empty_char);

int select_user_sign(char signs[2]);

int check_is_win(char m[SIZE][SIZE], int size, char sign);

int check_no_win(char m[SIZE][SIZE], int size, char empty_char);

POSITION auto_step(char m[SIZE][SIZE], int size, char empty_char);

void loop_game(char board[SIZE][SIZE], int size, char signs[2], int user_sign, int comp_sign, char empty_char);