#include "app.h"
// X, O

int main()
{
    
    srand(time(NULL));

    char board[SIZE][SIZE] = {
        { EMPTY_CHAR, EMPTY_CHAR, EMPTY_CHAR },
        { EMPTY_CHAR, EMPTY_CHAR, EMPTY_CHAR },
        { EMPTY_CHAR, EMPTY_CHAR, EMPTY_CHAR },
    };

    char signs[2] = { 'X', 'O' };

    int user_sign = select_user_sign(signs);

    //Computer select its sign

    int comp_sign = user_sign == 0 ? 1 : 0;

    print_board(board, SIZE);

    loop_game(board, SIZE, signs, user_sign, comp_sign, EMPTY_CHAR);

    return 0;
}
