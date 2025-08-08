#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <assert.h>
#include <stdbool.h>

#define BRDSZ 6
#define MAXBRDS 200000
#define STRBUFFER 1000
#define MAXSTR (BRDSZ*BRDSZ+BRDSZ+2)
#define FRISTHYPHEN 1
#define SECONDTHYPHEN 2
#define ALPHABETNUM 26

typedef struct board{
   char tile [BRDSZ][BRDSZ];
   char tile_arr [MAXSTR];
   char hawk;
    int parent_index;
} board;

typedef struct state{
    board* AllBoards [MAXBRDS];
    int board_index;
} state;

int row = 0, column = 0, element_index = 0, row_index = 0, column_index = 0;
int parent_index = 0,board_index = 0, child_index = 0, moves = 1, redundant = 0;


bool file2str(const char* fname, char* str); // Returns the string
char* FillStr(const char* fname, char* str); // Returns string filled with the content of the file
bool CheckStrValid(char* str); // Returns true or false

state* str2state(const char* str);
state* ConverStr2State(const char* str); // Returns a state 'list'
bool CheckBoardValid(state* list); // Return true if kind of letters equels column

int solve(state* list, bool verbose);
bool CheckBoardSolved(state* list); // Returns true if solved
char* PushTiles(state* list); // Returns the list
bool CheckUnique(state* list); // Returns true if the board is unique
int CountMoves(int moves); // Returns moves

/*
void PrintSteps(state* list); // Print the steps
*/



int main (void){
    char str [MAXSTR];
    const char* fname = "test.txt";
    bool result = file2str(fname, str);
    //printf("Response of file2str : [%s]\n", result ? "true" : "false");
    state* list = str2state(str);
    int m = solve(list, true);
    printf("Moves from main : [%d]\n", m);
    return 0;
}

bool file2str(const char* fname, char* str){
    //printf("_____file2str_______________________________\n");
    FillStr(fname,str); // Returns string filled with the content of the file
    return CheckStrValid(str); // Returns true or false
}

state* str2state(const char* str){
    //printf("_____str2state______________________________\n");
    state* list = ConverStr2State(str); // Returns a state 'list'
    return list;
}


char* FillStr(const char* fname, char* str){
    //printf("_____FillStr____________________________\n");
    // Open the file
    FILE* fp = fopen(fname, "r");
    // Check the file is NULL
    if(fp == NULL){
        printf("Error\n");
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
    // Returs the string
    return str;
}
bool CheckStrValid(char* str){
    //printf("_____CheckStrValid______________________\n");
    // Check if the string is the correct size (6*6)
    if ((int)strlen(str) > MAXSTR){
        printf("The string is not in the correct size (6*6)\n");
        return false;
    }
    // Check if the string contains non-letter symbols or '-'
    for(element_index = 0; element_index < MAXSTR && str[element_index] != '\0'; element_index++){
        if((!(str[element_index] >= 'A' && str[element_index] <= 'Z') || str[element_index] == '-')){
            printf("The string contains non-letter symbols or '-'\n");
            return false;
        }
    }
    // Check the hawk tile is on the corect position
    if(str[1] != '-'){
        printf("The hawk tile is not on the corect position\n");
        return false;
    }
    // Check if the string misses letters for each line
    for(int element_index = 0; element_index < MAXSTR && str[element_index] != '\0'; element_index++ ){
        if(str[element_index] == '-'){
            row ++;
        }
        if(row >= FRISTHYPHEN && row < SECONDTHYPHEN){
            column ++;
        }
    }
    column = column - 1;
    printf("Rows : %d, Columns : %d\n", row, column);
    if((int)strlen(str) != (row * column + row + 1)){
        printf("The string misses letters for lines\n");
        return false;
    }
    //printf("The string : %s\n", str);
    //printf("Strlen : %ld\n", (int)strlen(str));
    // Returns true
    return true;
}


state* ConverStr2State(const char* str){
    //printf("_____ConverStr2State____________________\n");
    // Allocate memory for the state structure list
    state* list = malloc(sizeof(state));
    if(list == NULL){
        printf("Memory allocation for list is failed\n");
    }
    // Initialize for list
    // Board_index = 0
    list->board_index = board_index;
    //printf("List->board_index : %d\n", list->board_index);
    // Allocate memory for each board in AllBoard
    for(board_index = 0; board_index < MAXBRDS; board_index ++){
        list->AllBoards[board_index] = malloc(sizeof(board));
        if(list->AllBoards[board_index] == NULL){
            printf("Memory allocation for [%d] board is failed\n", board_index);
            // Free the memory if the allocationis failed
            for(int free_index = 0; free_index < board_index; free_index ++){
                free(list->AllBoards[free_index]);
            }
            free(list);
            return NULL;
        }
    }
    board_index = 0; // Reset board_index after allocation
    // Initialize the first board in AllBoard by assigning the string    
    board* parent_board = list->AllBoards[parent_index];
    // Hawk
    parent_board->hawk = str[0];
    printf("List->AllBoards[0]->hawk : %c\n", parent_board->hawk);
    // Array : tile_arr
    int output_index = 0;
    for(element_index = 1; str[element_index] != '\0'; element_index ++){
        if(str[element_index] != '-'){
            parent_board->tile_arr[output_index++] = str[element_index];
        }
    }
    parent_board->tile_arr[output_index] = '\0';
    printf("List->AllBoards[0]->tile_arr : %s\n", parent_board->tile_arr);
    // 2D array : tile
    element_index = 0;
    for(row_index = 0; row_index < row; row_index ++){
        for(column_index = 0; column_index < column; column_index ++){
            if(element_index < output_index){
                parent_board->tile[row_index][column_index] = parent_board->tile_arr[element_index++];
        }
        parent_board->tile[row_index][column] = '\0';
        }
    }
    printf("list->AllBoards[%d]->tile : \n", parent_index);
    for(row_index = 0; row_index < row; row_index ++){
        printf("%s\n", parent_board->tile[row_index]);
    }
    // Parent_index = 0
    parent_board->parent_index = parent_index;
    printf("List->AllBoards[0]->parent_index : %d\n", parent_board->parent_index);
    // Return state list
    return list;
}


bool CheckBoardValid(state* list){
    //printf("___CheckBoardValid_______________________________\n");
    board* parent_board = list->AllBoards[parent_index];
    int letter_count[ALPHABETNUM] = {0};
    int unique_count = 0;
	// Check if has valid number kind of letters (should be 'column' kind of latters)
    // Check how many kind of letters on the board
    printf("The length of the string : [%d]\n", (int)strlen(parent_board->tile_arr));
    for(element_index = 0; element_index < (int)strlen(parent_board->tile_arr); element_index ++){
        char ch = parent_board->tile_arr[element_index];
        if(ch >= 'A' && ch <= 'Z'){
            int index = ch - 'A';
            if(letter_count[index] == 0){
                unique_count ++;
            }
            letter_count[index] = 1;
        }
    }
    printf("The unique letter count : [%d]\n", unique_count);
    // If the number equels column 
    if(unique_count == column){
        printf("The board is valid\n");
        return true;
    }else{
        printf("The board is invalid\n");
        return false;
    }
}

bool CheckBoardSolved(state* list){
    //printf("_____CheckBoardSolved___________________\n");
    board* currentboard = list->AllBoards[board_index];
    //printf("Board_index : %d\n", board_index);
    //printf("Board->tile_arr : %s\n", currentboard->tile_arr);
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
                return false;
            }
        }
    }
    return true; 
}


int solve(state* list, bool verbose){
    //printf("_____solve__________________________________\n");
    // Might need to use while when all functions are done
    if(!CheckBoardValid(list)){
        return -1;
    }
    while(list->board_index <= MAXBRDS){
        if(CheckBoardSolved(list)){
            printf("The list is solved!(from solve function)\n");
            return 0;
        }else{
            printf("The list is not solved!(from solve function)\n");
            // Loop for (column) times
            for(child_index = 1; child_index <= column; child_index ++){
                printf("moves : [%d]\n", moves);
                // (baord_index ++)
                board_index ++;
                list->board_index = board_index;
                //printf("list->board_index : [%d]\n", list->board_index);
                PushTiles(list);
                // CheckBoardSolved: Check if the board is solved (use baord_index)
                // If solved
                if(CheckBoardSolved(list)){
                    // CountMoves: Count the moves
                    printf("moves : [%d]\n", moves);
                    printf("Redundant : [%d]\n", redundant);
                    printf("The list is solved!(from solve function)\n");
                    // Printsteps: If verbose is 1: return moves and print the steps
                    if(verbose == 1){
                       // If verbose is 0: return moves
                    return moves; 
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
                        printf("Baord_index stay the smae : [%d]\n", list->board_index);
                    }
                }
            }
            printf("XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX\n");
            moves++;
            parent_index ++;
            printf("parent_index : [%d]\n", parent_index);
        }
        printf("while loop : [%d]\n", parent_index);
    }
    printf("Unsolvable board\n");
    return -1;
}


char* PushTiles(state* list){
    printf("_____PushTiles__________________________\n");
    // Copy a board from parent board
    board* currentboard = list->AllBoards[list->board_index];
    // Copy a board from parent board
    memcpy(currentboard, list->AllBoards[parent_index], sizeof(board));
    // Assign parent_index
    currentboard->parent_index = parent_index;
    printf("[ Initial ] Child board [%d] / Board_index [%d] / Parent_index [%d]: \n", child_index, list->board_index, currentboard->parent_index);
    printf("Hawk [%c]\n", currentboard->hawk);
    for(row_index = 0; row_index < row; row_index ++){
        printf("%s\n", currentboard->tile[row_index]);
    }
    // Push the tile
    // Store the currentboard->hawk [row][child_index]
    int current_column = child_index - 1;
    //printf("The current column : [%d]\n", current_column);
    char new_hawk = currentboard->tile[row - 1][current_column];
   // printf("The new hawk : [%c]\n", new_hawk);
    //printf("Push it_____ \n");
    //printf("The new_hawk : %c\n", currentboard->hawk);

    // Push tiles form the bottom to the second row
    for(row_index = row; row_index > 0; row_index --){
        currentboard->tile[row_index][current_column] = currentboard->tile[row_index - 1][current_column];
    }

    // Replace the first row with the hawk tile
    currentboard->tile[0][current_column] = currentboard->hawk;
    // Replace the hawk tile with the new hawk 
    currentboard->hawk = new_hawk;
    // Print the pushed board
    printf("[ Pushed ]\n");
    printf("The new hawk : [%c]\n", new_hawk);
    for(row_index = 0; row_index < row; row_index ++){
        printf("%s\n", currentboard->tile[row_index]);
    }
        
    // Store the tile_arr
    *currentboard->tile_arr = '\0';
    for(row_index = 0; row_index < row; row_index++){
        strcat(currentboard->tile_arr, currentboard->tile[row_index]);
    }
    //printf("Pushed tile_arr : [%s]\n", currentboard->tile_arr);
    return currentboard->tile_arr;
}

bool CheckUnique(state* list){
    //printf("_____CheckUnique________________________\n");
    // CheckUnique: Check if the board is unique
    // Compare the tile_arr with all others on list : 0 to (baord_index -1) (as board_index includes the current board)
    //printf("list->board_index : [%d]\n", list->board_index);
    board* currentboard = list->AllBoards[board_index];
    for(element_index = 0; element_index < list->board_index; element_index ++){
        if(strcmp(currentboard->tile_arr, list->AllBoards[element_index]->tile_arr) == 0){
            //printf("\nThe board is not unique\n");
            return false;
        }
    }
    //printf("\nThe board is unique\n");
    return true;
}

/*
void PrintSteps(state* list){

}
*/

