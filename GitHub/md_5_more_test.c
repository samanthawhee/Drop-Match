#include "mydefs.h"
int row = 0, column = 0, element_index = 0, row_index = 0, column_index = 0;
int parent_index = 0,board_index = 0, child_index = 0, steps = 0, redundant = 0;

// file2str
char* FillStr(const char* fname, char* str); 
bool CheckStrValid(char* str); 
// str2state
state* ConverStr2State(const char* str); 
bool CheckBoardValid(state* list); 
// slove
bool CheckBoardSolved(state* list); 
void PushTiles(state* list); 
bool CheckUnique(state* list); 
int CountMoves(state* list, int board_index); 
int* CountMovesStr(state* list, int board_index);
void PrintSteps(state* list, int* count_str);

bool file2str(const char* fname, char* str){

    FillStr(fname,str); 
    return CheckStrValid(str); 
}

state* str2state(const char* str){

    state* list = ConverStr2State(str); 
    return list;
}

int solve(state* list, bool verbose){

    // Check if the board is valid
    if(!CheckBoardValid(list)){
        return -1;
    } 
    parent_index = 0,board_index = 0, child_index = 0, redundant = 0;
    while(list->board_index <= MAXBRDS){
        if(CheckBoardSolved(list)){
            // Board is solved
            if(column == 1){
                return 0;
            }else{
            return CountMoves(list, board_index) + 1;
            }
        }else{
            // Board is not solved
            // Loop for (column) times
            for(child_index = 1; child_index <= column; child_index ++){
                // (baord_index ++)
                board_index ++;
                list->board_index = board_index;
                PushTiles(list);
                // CheckBoardSolved: Check if the board is solved (use baord_index)
                if(CheckBoardSolved(list)){
                    // Board is solved
                    if(verbose == true){
                        // verbose == true: print the steps and return moves
                        int* count_str = CountMovesStr(list, board_index);
                        PrintSteps(list, count_str);
                        return CountMoves(list, board_index) + 1;
                    }else{
                        // verbose == false: return moves
                        return CountMoves(list, board_index) + 1; 
                    }
                }else{
                    // If not solved  
                    // CheckUnique: Check if the board is unique
                    if(CheckUnique(list)){
                    // if unique   
                    }else{
                    // if not unique
                        // Use the same board index (board_index --)
                        redundant ++;
                        list->board_index --; 
                    }
                }
            }
            parent_index ++;
        }
    }
    return -1;
}

char* FillStr(const char* fname, char* str){

    // Open the file
    FILE* fp = fopen(fname, "r");
    // Check the file is NULL
    if(fp == NULL){
        return false;
    }
    // Initialize the string
    str[0] = '\0';
    // Converts file definition of starting board into the string
    char line[STRBUFFER];
        while( fgets(line, STRBUFFER, fp) != NULL){
            line[strcspn(line, "\n")] = '-';
            strcat(str, line);
        }
    int len = strlen(str);
    if(len > 0 && str[len - 1] == '-'){
        str[len - 1] = '\0';
    }
    fclose(fp);
    // Delete redundant newline
    for(element_index = 0; element_index < len; element_index++){
        if(str[element_index] == '-' && str[element_index + 1] == '-'){
            str[element_index] = '\0';
        }
    }

    return str;
}

bool CheckStrValid(char* str){

    // Check if the string is the correct size (6*6)
    if ((int)strlen(str) > MAXSTR){
        return false;
    }
    // Check if the string contains non-letter symbols or '-'
    for(element_index = 0; element_index < MAXSTR && str[element_index] != '\0'; element_index++){
        if(!(str[element_index] >= 'A' && str[element_index] <= 'Z') && !(str[element_index] == '-')){
            return false;
        }
    }
    // Check the hawk tile is on the corect position
    if(str[1] != '-'){
        return false;
    }
    // Check if the string misses letters for each line
    row = 0, column = 0;
    for(int element_index = 0; element_index < MAXSTR && str[element_index] != '\0'; element_index++ ){
        if(str[element_index] == '-'){
            row ++;
        }
        if(row >= FRISTHYPHEN && row < SECONDTHYPHEN){
            column ++;
        }
    }
    column = column - 1;
    if((int)strlen(str) != (row * column + row + 1)){
        return false;
    }
    // Check if the string is exceeded (6*6)
    if (row > 6 || column > 6){
        return false;
    }

    return true;
}


state* ConverStr2State(const char* str){

    // Allocate memory for the state structure list
    state* list = malloc(sizeof(state));
    if(list == NULL){
        return NULL;
    }
    // Initialize for list
    // Board_index = 0
    list->board_index = board_index;
    // Allocate memory for each board in AllBoard
    for(board_index = 0; board_index < MAXBRDS; board_index ++){
        list->AllBoards[board_index] = malloc(sizeof(board));
        if(list->AllBoards[board_index] == NULL){
            // Free the memory if the allocationis failed
            for(int free_index = 0; free_index < board_index; free_index ++){
                free(list->AllBoards[free_index]);
            }
            free(list);
            return NULL;
        }
    }

    // Reset board_index after allocation
    board_index = 0; 
    // Initialize the first board in AllBoard by assigning the string    
    board* current_board = list->AllBoards[board_index];

    // Hawk
    current_board->hawk = str[0];

    // Array : tile_arr
    int output_index = 0;
    for(element_index = 1; str[element_index] != '\0'; element_index ++){
        if(str[element_index] != '-'){
            current_board->tile_arr[output_index++] = str[element_index];
        }
    }
    current_board->tile_arr[output_index] = '\0';

    // 2D array : tile
    element_index = 0;
    for(row_index = 0; row_index < row; row_index ++){
        for(column_index = 0; column_index < column; column_index ++){
            if(element_index < output_index){
                current_board->tile[row_index][column_index] = current_board->tile_arr[element_index++];
        }
        current_board->tile[row_index][column] = '\0';
        }
    }
    // Parent_index = 0
    current_board->parent_index = parent_index;

    return list;
}


bool CheckBoardValid(state* list){

    board* current_board = list->AllBoards[board_index];
    int letter_count[ALPHABETNUM] = {0};
    int unique_count = 0;

	// Check if has valid number kind of letters (should be 'column' kind of latters)
    // Check how many kind of letters on the board
    for(element_index = 0; element_index < (int)strlen(current_board->tile_arr); element_index ++){
        char ch = current_board->tile_arr[element_index];
        if(ch >= 'A' && ch <= 'Z'){
            int index = ch - 'A';
            if(letter_count[index] == 0){
                unique_count ++;
            }
            letter_count[index] = 1;
        }
    }
    // If the number equels column 
    if(unique_count == column){
        // The board is valid
        return true;
    }else{
        // The board is invalid
        return false;
    }
}

bool CheckBoardSolved(state* list){

    board* currentboard = list->AllBoards[board_index];
    // If board only has a char, return true
    if(strlen(currentboard->tile_arr) == 1){
        return true;
    }
    // Check if solved
    for(column_index = 0; column_index < column; column_index++){
        char topcar = currentboard->tile[1][column_index];
        for(row_index = 0; row_index < row; row_index ++){
            char current_char = currentboard->tile[row_index][column_index];            
            if(current_char != topcar){
                // Board is not solved
                return false;
            }
        }
    }
    // Board is solved
    return true; 
}

void PushTiles(state* list){

    board* currentboard = list->AllBoards[list->board_index];
    // Copy a board from parent board
    memcpy(currentboard, list->AllBoards[parent_index], sizeof(board));
    // Assign parent_index
    currentboard->parent_index = parent_index;

    // Push the tile
    // Store the currentboard->hawk [row][child_index]
    int current_column = child_index - 1;
    char new_hawk = currentboard->tile[row - 1][current_column];

    // Push tiles form the bottom to the second row
    for(row_index = row; row_index > 0; row_index --){
        currentboard->tile[row_index][current_column] = currentboard->tile[row_index - 1][current_column];
    }

    // Replace the first row with the hawk tile
    currentboard->tile[0][current_column] = currentboard->hawk;
    // Replace the hawk tile with the new hawk 
    currentboard->hawk = new_hawk;
        
    // Store the tile_arr
    *currentboard->tile_arr = '\0';
    for(row_index = 0; row_index < row; row_index++){
        strcat(currentboard->tile_arr, currentboard->tile[row_index]);
    }
}

bool CheckUnique(state* list){

    // CheckUnique: Check if the board is unique
    // Compare the tile_arr with all others on list : 0 to (baord_index -1) (as board_index includes the current board)

    board* currentboard = list->AllBoards[board_index];
    for(element_index = 0; element_index < list->board_index; element_index ++){
        if(strcmp(currentboard->tile_arr, list->AllBoards[element_index]->tile_arr) == 0){
            //printf("\nThe board is not unique\n");
            return false;
        }
    }
    return true;
}

int CountMoves(state* list, int board_index){

    if(list->AllBoards[board_index]->parent_index == 0){
        return 0;
    }
    int previous_parent = list->AllBoards[board_index]->parent_index;

    return 1 + CountMoves(list, previous_parent);
}

int* CountMovesStr(state* list, int board_index){

    // Count the move steps board_index into a string
    int board_index_steps[STRBUFFER] = {0};
    steps = 0;
    board_index_steps[0] = board_index;
    while(list->AllBoards[board_index]->parent_index !=0 && steps < STRBUFFER - 1){
        int previous_parent = list->AllBoards[board_index]->parent_index;
        steps ++;
        board_index_steps[steps] = previous_parent;
        board_index = previous_parent;
    }
    steps ++;
    static int reversed[STRBUFFER] = {0};
    // Reverse the non-zero elements in to reversed string
    for(element_index = 0; element_index < steps; element_index ++){
        reversed[element_index + 1] = board_index_steps[steps - 1 - element_index];
    }
    // Set up reversed[0] = 0
    reversed[0] = 0;

    return reversed;
}

void PrintSteps(state* list, int* count_str){

    for(element_index = 0; element_index <= steps; element_index ++){
        int print_board_index = count_str[element_index];
        for(row_index = 0; row_index < row; row_index ++){
        printf("%s\n", list->AllBoards[print_board_index]->tile[row_index]);
        }
        if(element_index < steps){
            printf("\n");
        }
    }
}

void test(void){
    // File to string
    // Check if the string is the correct size (< MAXSTR)
    char* Valid_Str1 = "A-AB-AB-BA-BA";
    assert(CheckStrValid(Valid_Str1));
    // Check if the string contains non-letter symbols or '-'
    char* Valid_Str2 = "A-AB>AB+BA?BA";
    assert(!CheckStrValid(Valid_Str2));
    // Check the hawk tile is on the corect position
    char* Valid_Str3 = "AAAB-AB-BA-BA";
    assert(!CheckStrValid(Valid_Str3));
    // Check if the string misses letters for each line
    char* Valid_Str4 = "A-A-AB-B-BA";
    assert(!CheckStrValid(Valid_Str4));
    // Check if the string is exceeded (6*6)
    char* Valid_Str5 = "A-AB-AB-AB-BA-AB-AB-AB-AB";
    assert(!CheckStrValid(Valid_Str5));

    // Test case 1: can be solved
    char* TestCase1 = "A-ABCD-ABCD-ABCD-ACBD-ABCD";
    assert(CheckStrValid(TestCase1));
    state* State1 = str2state(TestCase1);
    assert(!CheckBoardSolved(State1));
    assert(solve(State1, false) == 8);

    // Test case 2: have been solved
    char* TestCase2 = "A-ABCDE-ABCDE-ABCDE-ABCDE-ABCDE-ABCDE";
    assert(CheckStrValid(TestCase2));
    state* State2 = str2state(TestCase2);
    assert(CheckBoardSolved(State2));

    // Test case 3: can not be solved
    char* TestCase3 = "A-ABCDE-ABCDE-ACCAE-DBCDE-ABBDE-ABCDE";
    assert(CheckStrValid(TestCase3));
    state* State3 = str2state(TestCase3);
    assert(!CheckBoardSolved(State3));
    assert(solve(State1, false) == -1);
}
