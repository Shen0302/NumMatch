#include "ext_nm.h"

// --------------------------
// Fill board with random numbers
// --------------------------
board randfill(int n) {
    board b;
    srand(n);
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            b.board[i][j] = rand() % MAX_NUM + 1;
        }
    }
    return b;
}

// --------------------------
// Attempt to match a pair
// --------------------------
bool take(board* p, pair z) {
    if(p == NULL || !inBounds(z)) return false;
    if(is_valid_match(p, z)) {
        match(p, z);
        return true;
    }
    return false;
}

// --------------------------
// Check if a pair is within board bounds
// --------------------------
bool inBounds(pair z) {
    return z.x1 >= 0 && z.x1 < WIDTH && z.y1 >= 0 && z.y1 < HEIGHT &&
           z.x2 >= 0 && z.x2 < WIDTH && z.y2 >= 0 && z.y2 < HEIGHT;
}

// --------------------------
// Check if numbers are equal or sum to 10
// --------------------------
bool check_numbers(board* p, pair z) {
    if(z.x1 == z.x2 && z.y1 == z.y2) return false;
    int num1 = p->board[z.y1][z.x1];
    int num2 = p->board[z.y2][z.x2];
    if(num1 == EMPTY || num2 == EMPTY) return false;
    return is_EqualNumInBoard(p, z) || is_Sum10(p, z);
}

// --------------------------
// Check if path between numbers is clear
// Supports 8 directions
// --------------------------
bool check_position(board* p, pair z) {
    int dx = z.x2 - z.x1;
    int dy = z.y2 - z.y1;

    if(abs(dx) <= 1 && abs(dy) <= 1) return true;

    int sx = (dx > 0) - (dx < 0);
    int sy = (dy > 0) - (dy < 0);

    if(sx != 0 && sy != 0 && abs(dx) != abs(dy)) return false;

    int x = z.x1 + sx;
    int y = z.y1 + sy;
    while(x != z.x2 || y != z.y2) {
        if(p->board[y][x] != EMPTY) return false;
        x += sx;
        y += sy;
    }
    return true;
}

// --------------------------
// Check if a pair is a valid match
// --------------------------
bool is_valid_match(board* p, pair z) {
    if(p == NULL || !inBounds(z)) return false;
    return check_numbers(p, z) && check_position(p, z);
}

// --------------------------
// Remove matched numbers from board
// --------------------------
void match(board* p, pair z) {
    p->board[z.y1][z.x1] = EMPTY;
    p->board[z.y2][z.x2] = EMPTY;
}

// --------------------------
// Helper functions
// --------------------------
bool is_EqualNumInBoard(board* p, pair z) {
    return p->board[z.y1][z.x1] == p->board[z.y2][z.x2];
}

bool is_Sum10(board* p, pair z) {
    return p->board[z.y1][z.x1] + p->board[z.y2][z.x2] == 10;
}

bool are_boards_equal(board* p1, board* p2) {
    for(int i = 0; i < HEIGHT; i++)
        for(int j = 0; j < WIDTH; j++)
            if(p1->board[i][j] != p2->board[i][j]) return false;
    return true;
}

bool isUnique(board* board_list, int end, board* checked_board) {
    for(int i = 0; i < end; i++)
        if(are_boards_equal(&board_list[i], checked_board)) return false;
    return true;
}

bool isFinalBoard(board* p) {
    for(int i = 0; i < HEIGHT; i++)
        for(int j = 0; j < WIDTH; j++)
            if(p->board[i][j] != EMPTY) return false;
    return true;
}

// --------------------------
// BFS solver
// --------------------------
bool solve(int seed) {
    static board board_list[SIZEOFLIST];
    board init_board = randfill(seed);

    int f = 0;
    int end = 0;
    board_list[end++] = init_board;

    int dir[8][2] = {
        {0,1},{1,0},{0,-1},{-1,0},
        {1,1},{-1,1},{1,-1},{-1,-1}
    };

    while(f < end) {
        board parent_board = board_list[f++];
        for(int y1 = 0; y1 < HEIGHT; y1++) {
            for(int x1 = 0; x1 < WIDTH; x1++) {
                if(parent_board.board[y1][x1] == EMPTY) continue;
                for(int d = 0; d < 8; d++) {
                    int dx = dir[d][0];
                    int dy = dir[d][1];
                    int x2 = x1 + dx;
                    int y2 = y1 + dy;
                    while(x2 >= 0 && x2 < WIDTH && y2 >= 0 && y2 < HEIGHT) {
                        if(parent_board.board[y2][x2] == EMPTY) {
                            x2 += dx;
                            y2 += dy;
                            continue;
                        }
                        pair current_pair = {x1,y1,x2,y2};
                        if(is_valid_match(&parent_board,current_pair)) {
                            board child_board = parent_board;
                            match(&child_board,current_pair);
                            if(isFinalBoard(&child_board)) return true;
                            if(isUnique(board_list,end,&child_board) && end < SIZEOFLIST)
                                board_list[end++] = child_board;
                        }
                        break;
                    }
                }
            }
        }
    }
    return false;
}

// --------------------------
// Simple test
// --------------------------
void test(void) {
    board b1 = randfill(6);
    board b2 = randfill(6);
    assert(are_boards_equal(&b1,&b2));

    pair p1 = {0,0,1,0};
    pair p2 = {1,1,1,2};
    take(&b1,p1);
    take(&b2,p2);
}
