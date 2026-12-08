#include "board.h"

#include <stdio.h>
#include <stdlib.h>

int check_range(int i, int size)
{
	return i >= 0 && i < size;
}

int is_cell_empty(char m[SIZE][SIZE], int i, int j, char empty_char)
{
	return m[i][j] == empty_char;
}


int check_position(char board[SIZE][SIZE], int size, int i, int j, char empty_char)
{
    return check_range(i, size) && check_range(j, size) && is_cell_empty(board, i, j, empty_char);
}

void print_board(char m[SIZE][SIZE], int size)
{
	for (int i = 0; i < size; ++i) 
	{
		for (int j = 0; j < size; ++j)
		{
			printf("%2c", m[i][j]);
		}
		printf("\n");
	}
}

int select_user_sign(char signs[2])
{
    int user_sign = -1;

    do
    {
        printf("Choose your letter (X [0] or O [1]):");

        int ret = scanf("%d", &user_sign);

        if (ret != 1 || user_sign != 0 && user_sign != 1)
        {
            printf("Incorrect select sign. Please try again\n");
            
            char c = 0;

            while ((c = getchar()) != '\n' && c != EOF) {}

            continue;
        }

        break;
    } while (1);

    return user_sign;
}

int check_is_win(char board[SIZE][SIZE], int size, char sign)
{
    int counter[4] = { 0 };

    for (int i = 0; i < size; ++i)
    {
        if (board[i][i] == sign)
        {
            ++counter[0];
        }
        
        if (board[i][size - i - 1] == sign)
        {
            ++counter[1];
        }
        
        if (board[size / 2][i] == sign)
        {
            ++counter[2];
        }
        
        if (board[i][size / 2] == sign) 
        {
            ++counter[3];
        }
    }
    
    int is_win = 0;
    
    for (int i = 0; !is_win && i < sizeof(counter) / sizeof(counter[0]); ++i)
    {
        is_win = (counter[i] == size);
    }
    
    return is_win;
}

int check_no_win(char board[SIZE][SIZE], int size, char empty_char)
{
    int empty_cells = 0;
    
    for (int i = 0; i < size; ++i)
    {
        for (int j = 0; j < size; ++j)
        {
            empty_cells = (board[i][j] == (empty_char)) ? ++empty_cells : empty_cells;
        }
    }
    
    return empty_cells == 0;
}

POSITION auto_step(char board[SIZE][SIZE], int size, char empty_char)
{
    POSITION p;
    do
    {
        p.i = rand() % size;
        p.j = rand() % size;

        if (!is_cell_empty(board, p.i, p.j, empty_char))
        {
            continue;
        }

        break;
    } while (1);

    return p;
}

void loop_game(char board[SIZE][SIZE], int size, char signs[2], int user_sign, int comp_sign, char empty_char)
{
    while (1)
    {
        printf("Place your sign into position:");

        int i, j;

        int ret = scanf("%d %d", &i, &j);

        if (ret != 2 || !check_position(board, size, i, j, EMPTY_CHAR))
        {
            printf("Incorrect position. Please try again\n");
            continue;
        }

        board[i][j] = signs[user_sign];

        print_board(board, size);

        if (check_is_win(board, size, signs[user_sign]))
        {
            printf("You're winner!!!\n");
            break;
        }

        if (check_no_win(board, size, EMPTY_CHAR))
        {
            printf("No winner!!\n");
            break;
        }

        POSITION position = auto_step(board, size, empty_char);

        printf("My step:\n");

        board[position.i][position.j] = signs[comp_sign];

        if (check_is_win(board, size, signs[comp_sign]))
        {
            printf("Computer is winner!!!\n");
            break;
        }

        if (check_no_win(board, size, EMPTY_CHAR))
        {
            printf("No winner!!\n");
            break;
        }

        print_board(board, size);
    }
}