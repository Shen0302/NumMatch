#pragma once


#define HEIGHT 4
#define WIDTH 5
#define SIZEOFLIST 100000
#define MAX_NUM 9
#define EMPTY 0

typedef struct board {
    int board[HEIGHT][WIDTH];
} board;

// Function prototypes
board randfill(int n);
bool take(board* p, pair z);
bool solve(int seed);
void test(void);

// Helper functions
bool inBounds(pair z);
bool check_position(board* p, pair z);
bool check_numbers(board* p, pair z);
bool is_valid_match(board* p, pair z);
void match(board* p, pair z);
bool is_EqualNumInBoard(board* p, pair z);
bool is_Sum10(board* p, pair z);
bool are_boards_equal(board* p1, board* p2);
bool isUnique(board* board_list, int end, board* checked_board);
bool isFinalBoard(board* p);
