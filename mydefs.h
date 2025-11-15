#pragma once

/* Put other #includes here,
   your struct board, helper function
   prototypes etc.
*/
#define HEIGHT 4 
#define WIDTH 5

#define SIZEOFLIST 100000

#define MAX_NUM 9

#define EMPTY 0
typedef struct board
{
    int board[HEIGHT][WIDTH];
}board;

// Check if coordinates are in the board
bool inBounds(pair z);

// Check if two boards are equal
bool are_boards_equal(board* p1, board* p2);

// Check if the checked_board is the unique( never showed before)
bool isUnique(board *board_list, int end, board* checked_board);

// Check if two numbers in one board are same(if they are same and eight-related they can be matched)
bool is_EqualNumInBoard(board* p, pair z);

//Check if sum of two numbers is ten
bool is_Sum10(board* p, pair z); 

// Check if the board is the final board
bool isFinalBoard(board* p);

// Check if the numbers are suitable for match(it cannot match itself && the number cannot be empty && (sum is ten or they are same))
bool check_numbers(board* p, pair z);

// Check if the numbers' positions are suitable for match
bool check_position(board* p, pair z);

// Check if the numbers can be matched
bool is_valid_match(board* p, pair z);

// Match two numbers and turn them empty
void match(board* p, pair z);


