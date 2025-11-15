#include "nm.h"

bool solve(int seed)
{
    static board board_list[SIZEOFLIST];
    board init_board = randfill(seed);

    int f = 0;
    int end = 0;

    board_list[end] = init_board;
    end = 1;
    while(f < end){
        board parent_board = board_list[f];
        f++;

        for(int y1 = 0; y1 < HEIGHT; y1++){
            for(int x1 = 0; x1 < WIDTH; x1++){
                if(parent_board.board[y1][x1] == EMPTY){
                    continue;
                }

                int start_idx = y1 * WIDTH + x1;
                for(int idx2 = start_idx + 1; idx2 < HEIGHT * WIDTH; idx2++){
                    int y2 = idx2 / WIDTH;
                    int x2 = idx2 % WIDTH;
                    
                    if(parent_board.board[y2][x2] == EMPTY){
                        continue;
                    }
                    
                    pair current_pair = {x1, y1, x2, y2};
                    if(is_valid_match(&parent_board, current_pair)){
                        board child_board = parent_board;
                        match(&child_board, current_pair);

                        if(isFinalBoard(&child_board)){
                            return true;
                        }

                        if(isUnique(board_list, end, &child_board)){
                            if(end < SIZEOFLIST){
                                board_list[end] = child_board;
                                end++;
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

bool take(board* p, pair z)
{
    if(p == NULL){
        return false;
    }
    if(!inBounds(z)){
        return false;
    }

    if(is_valid_match(p,z)){
        match(p,z);
        return true;
    }
    return false;
}


board randfill(int n)
{
    board b;
    srand(n);
    for(int i = 0;i < HEIGHT;i++){
        for(int j = 0; j < WIDTH;j++){
            b.board[i][j] = rand()%MAX_NUM+1;
        }
    }
    return b;
}

void test(void)
{
    board test_board_A= randfill(6);;
    board test_board_B= randfill(6);;
    // 18866
    // 62725
    // 32795
    // 34448

    //test the coordinates if out of bounds
    assert(inBounds((pair){2,-1,1,0}) == false);
    assert(inBounds((pair){2,6,1,0}) == false);
    assert(inBounds((pair){2,6,1,7}) == false);

    // check horizon 88 and horizon 44 44 
    assert(is_EqualNumInBoard(&test_board_A, (pair){1, 0, 2, 0})); 
    assert(is_EqualNumInBoard(&test_board_A, (pair){1, 3, 2, 3}));
    assert(is_EqualNumInBoard(&test_board_A, (pair){3, 3, 2, 3}));

    assert(is_Sum10(&test_board_A, (pair){1, 1, 1, 0}));
    assert(is_Sum10(&test_board_A, (pair){0, 1, 1, 3}));

    // 2 2 Vertical 
    assert(take(&test_board_A,  (pair){1,1,1,2}));
    // 3 7 Horiz across gap
    assert(take(&test_board_A,  (pair){0,2,2,2}));

    assert(take(&test_board_B,  (pair){1,1,1,2}));
    assert(take(&test_board_B,  (pair){0,2,2,2}));

    assert(are_boards_equal(&test_board_A, &test_board_B));

    board test_board_C = {{{1,9,5,5},
                           {2,8,4,6},
                           {1,9,9,1},
                           {3,7,5,5}}};
    // Equal numbers
    assert(check_numbers(&test_board_C, (pair){2,0,3,0}) == true);
    // Sum to 10
    assert(check_numbers(&test_board_C, (pair){0,0,1,0}) == true);
    // Neither equal nor sum to 10
    assert(check_numbers(&test_board_C, (pair){0,0,2,0}) == false);
    // Same cell should fail
    assert(check_numbers(&test_board_C, (pair){1,1,1,1}) == false);

    // Test check_position()
    // Adjacent horizontally
    assert(check_position(&test_board_C, (pair){0,0,1,0}) == true);
    // Adjacent vertically
    assert(check_position(&test_board_C, (pair){0,0,0,1}) == true);

    board test_board_D = {{{1,9,0,0},
                           {0,0,0,0},
                           {0,0,0,0},
                           {0,0,0,0}}};
    // Sum 10 and path clear
    assert(is_valid_match(&test_board_D, (pair){0,0,1,0}) == true);
    // Out of bounds
    assert(is_valid_match(&test_board_D, (pair){0,0,4,0}) == false);
    // Same position
    assert(is_valid_match(&test_board_D, (pair){0,0,0,0}) == false);

}


bool inBounds(pair z){
    if(z.x1 < 0 || z.x1 >= WIDTH){
        return false;
    }
    if(z.y1 < 0 || z.y1 >= HEIGHT){
        return false;
    }
    if(z.x2 < 0 || z.x2 >= WIDTH){
        return false;
    }
    if(z.y2 < 0 || z.y2 >= HEIGHT){
        return false;
    }
    return true;
}

bool is_EqualNumInBoard(board* p, pair z){
    return (p->board[z.y1][z.x1] == p->board[z.y2][z.x2]);
}

bool is_Sum10(board* p, pair z){
    return (p->board[z.y1][z.x1] + p->board[z.y2][z.x2] == 10);
}



void match(board* p, pair z){
    p->board[z.y1][z.x1] = EMPTY;
    p->board[z.y2][z.x2] = EMPTY;
}

bool are_boards_equal(board* p1, board* p2){
    for(int row = 0; row < HEIGHT; row++){
        for(int col = 0; col < WIDTH; col++){
            if(p1->board[row][col] != p2->board[row][col]){
                return false;
            }
        }
    }
    return true;
}

bool isUnique(board *board_list, int end, board* checked_board){
    for(int i = 0; i < end; i++){
        if(are_boards_equal(&board_list[i],checked_board)){
            return false;
        }
    }
    return true;     
}

bool isFinalBoard(board* p){
    for(int row = 0; row < HEIGHT; row++){
        for(int col = 0; col < WIDTH; col++){
            if(p->board[row][col] != EMPTY){
                return false;
            }
        }
    }
    return true;
}

bool check_numbers(board* p, pair z){

    // The number in board cannot match with itself
    if(z.y1 == z.y2 && z.x1 == z.x2){
        return false;
    }
    
    int num1 = p->board[z.y1][z.x1];
    int num2 = p->board[z.y2][z.x2];

    // The number cannot be EMPTY
    if(num1 == EMPTY || num2 == EMPTY){
        return false;
    }

    return is_EqualNumInBoard(p,z) || is_Sum10(p,z);
}

bool check_position(board* p, pair z){

    // Horizal and vertical without gap
    if((z.x1 == z.x2 && abs(z.y1 - z.y2) == 1) ||
        (z.y1 == z.y2 && abs(z.x1 - z.x2) == 1)){
            return true;
    }

    int dx = z.x2 - z.x1;
    int dy = z.y2 - z.y1;

    if(dx != 0 && dy != 0 && abs(dx) != abs(dy)){
        return false;
    }
    // Check if the grinds eight-realated are empty
    int sx = (dx == 0) ? 0 : (dx > 0 ? 1 : -1);
    int sy = (dy == 0) ? 0 : (dy > 0 ? 1 : -1);

    int x = z.x1 + sx;
    int y = z.y1 + sy;
    while (x != z.x2 || y != z.y2)
    {
        if(p->board[y][x] != EMPTY)
        {
            return false;
        }
        x += sx;
        y += sy;
    }

    return true;
    
}

bool is_valid_match(board* p, pair z){
    if(p == NULL || !inBounds(z)){
        return false;
    }
    return check_numbers(p,z) && check_position(p,z);
}
