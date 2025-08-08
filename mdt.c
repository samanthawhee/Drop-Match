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
int row = 0, column = 0;
int parent_index = 0, boards_index = 0, s_index = 0, solved_index = 0;

typedef struct board{
   char tile [BRDSZ][BRDSZ];
   char tile_arr [MAXSTR];
   char hawk;
   int parent_index;
   int boards_index;
   int s_index;
   bool solved;
   bool unique;
} board;

typedef struct state{
    char board [MAXSTR];
    int parent_index;
    int boards_index;
    int s_index;
} state;


bool file2str(const char* fname, char* str);
state* str2state(const char* str);
int solve(state* s, bool verbose);
int boardisvalid(int row, int column, state* s);
int boardissolved(int row, int column, state* s);
board* boardinitialize(state* s);
int pushtile(int row, int column, board* boards, state* s);


int main (void){
    char str [MAXSTR];
    const char* fname = "test.txt";
    file2str(fname, str);
    state* s = str2state(str);
    printf("Test : %s (main)\n", s->board);
    solve(s, true);
    return 0;
}

bool file2str(const char* fname, char* str){
    printf("___file2str___________________________________\n");
    printf("----------------------------------------------\n");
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
    for(int i = 0; i < len; i++){
        if(str[i] == '-' && str[i + 1] == '-'){
            str[i] = '\0';
        }
    }
    // Check if the string is formed correctly
    // Check if the string is the correct size (6*6)
    if (strlen(str) > MAXSTR){
        printf("The string is not in the correct size (6*6)\n");
        return false;
    }
    //Check if the string contains non-letter symbols or '-'
    for(int i = 0; i < MAXSTR && str[i] != '\0'; i++){
        if(!(str[i] >= 'A' && str[i] <= 'Z' || str[i] == '-')){
            printf("The string contains non-letter symbols or '-'\n");
            return false;
        }
    }
    //Check the hawk tile is on the corect position
    if(str[1] != '-'){
        printf("The hawk tile is not on the corect position\n");
        return false;
    }

    //Check if the string misses letters for each line
    for(int j = 0; j < MAXSTR && str[j] != '\0'; j++ ){
        if(str[j] == '-'){
            row ++;
        }
        if(row >= FRISTHYPHEN && row < SECONDTHYPHEN){
            column ++;
        }
    }
    column = column - 1;
    printf("Rows : %d, Columns : %d\n", row, column);
    if(strlen(str) != (row * column + row + 1)){
        printf("The string misses letters for lines\n");
        return false;
    }
    
    printf("the content of the string : %s\n", str);
    printf("The number of cells of the string : %d\n", strlen(str));
    return true;
}

state* str2state(const char* str){
    printf("___str2state__________________________________\n");
    printf("----------------------------------------------\n");
    printf("the content of the string : %s\n", str);
    board* tem = malloc(sizeof(board));
    state* s = malloc(MAXBRDS * sizeof(board));
    int i = 0, j = 0, k = 0;

    // Set up tem -> tile
    while(str[k] != '\0' && i < row + 1) {
        if(str[k] == '-'){
            tem->tile[i][j] = '\0';
            i++;
            j = 0;
            k++;
        } else {
            if(j < column){
                tem->tile[i][j] = str[k];
                j++;
            }
            k++;
        }
    }
    
    if(j > 0 && i < row + 1){  // End the last row with a null  character if it wasn't aended by '-'
        tem->tile[i][j] = '\0';
    }
    
    printf("The tile board :\n");
    for(i = 0; i < row + 1; i++){
        if(tem->tile[i][0] != '\0'){
            printf("%s\n", tem->tile[i]);
        }
    }

    // Set up tem -> hawk
    tem->hawk = str[0];
    printf("The hawk of the tem board is : %c (tem -> tile)\n", tem->hawk);

    // Set up tem -> parent_index
    tem->parent_index = 0;
    printf("The index of the tem board : %d (tem -> parent_index)\n", tem->parent_index);

    // Sent up s -> board
    k = 0;
    for(i = 0; i < row + 1; i++){
        for(j = 0; j < column && tem->tile[i][j] != '\0'; j++){
                s[s_index].board[k] = tem->tile[i][j];
                k++;
        }
        s[s_index].board[k] = '\0';
    }
    s[s_index].board[k] = '\0';
    printf("The board array : %s (s -> board)\n", s[s_index].board);
    printf("The number of the board array : %d\n", strlen(s[s_index].board));
    s[s_index].s_index = s_index;
    s[s_index].parent_index = parent_index;
    s[s_index].boards_index = boards_index;
    printf("The initial string [%d] on s : %s, the parent_index : [%d], The board_index : [%d], the s_index : [%d]\n", s_index, s[s_index].board, s[s_index].parent_index, s[s_index].boards_index, s[s_index].s_index);
    free(tem);
    printf("The allocated momery 'tem' has been freed (str2state function)\n");
    return s;
}

int solve(state* s, bool verbose){
    printf("___solve______________________________________\n");
    printf("----------------------------------------------\n");
    printf("The initial board : %s\n", s->board);
    // Check if the board is valid to push
    if(boardisvalid(row, column, s) == 1){
        printf("The board is valid to push (solve function)\n");
    }else{
        printf("The board is not valid to push (solve function)\n");
    }
    if(boardissolved(row, column, s) == 0){
        printf("The board is solved (solve function)\n");
    }else{
        printf("The board is not solved (solve function)\n");
    }
    board* boards = boardinitialize(s);
    pushtile(row, column, boards, s);
    free(s);
    printf("The allocated momery 's' has been freed (solve function)\n");
}

int boardisvalid(int row, int column, state* s){
    printf("___boardisvalid_______________________________\n");
    int seen[ALPHABETNUM] = {0}, letter_count[ALPHABETNUM] = {0};
    char letter_arr[BRDSZ];
    int i = 0, j = 0, k = 0, n = 0, count = 0, hawk_count = 0;

    // Check the count of the unique letters is correct, return -1 if not
    for(i = 0; i < strlen(s->board); i++){
        if(s->board[i] >= 'A' && s->board[i] <= 'Z'){
            k = s->board[i] - 'A';
            if(!seen[k] && j < BRDSZ){
                seen[k] = 1;
                letter_arr[j++] = s->board[i];        
            }    
        }
    }
    letter_arr[j] = '\0';
    printf("The letter in the board : %s\n", letter_arr);
    if(strlen(letter_arr) != column){
        printf("The count of the unique letters is not correct : %d (strlen(letter_arr)) equels %d (column)\n", strlen(letter_arr), column);
        return -1;
    }else{
        printf("The count of the unique letters is correct : %d (strlen(letter_arr)) equels %d (column)\n", strlen(letter_arr), column);
    } 

    // Check the count of each unique letters is correct, return -1 if not
    for(i = 0; i < strlen(s->board); i++){
        if(s->board[i] >= 'A' && s->board[i] <= 'Z'){
            k = s->board[i] - 'A';
            letter_count[k] ++;
        }
    }
    printf("The count of unique letters : \n");
    for(i = 0; i < ALPHABETNUM; i++){
        if(letter_count[i] > 0){
            printf("%c : %d\n", 'A' + i, letter_count[i]);
        }
    }
    for(i = 0; i < ALPHABETNUM; i++){
        if(letter_count[i] == row){
            count++;
        }
        if(letter_count[i] == row + 1){
            hawk_count++;
        }
    }
    printf("count : %d,  hawk_count : %d\n", count, hawk_count);
    if(count == column -1 && hawk_count == 1){
        printf("The count of each unique letters is correct\n");
    }else{
        printf("The count of each unique letters is not correct\n");
        return-1;
    }
    return 1;
}

int boardissolved(int row, int column, state* s){
    printf("___boardissolved______________________________\n");
    // Check if the board is solved, return 0 if so
    board* tem = malloc(sizeof(board));
    int i = 0, j = 0, k = 0, n = 0;
    tem->tile[0][0]= s->board[k++];
    tem->tile[0][1] = '\0';
    for(i = 1; i < row + 1; i++){
        for(j = 0; j < column; j++){
            tem->tile[i][j] = s->board[k++];
        }
        tem->tile[i][column] = '\0';
    }
    printf("The board :\n");
    for(i = 0; i < row + 1; i++){
        printf("%s\n", tem->tile[i]);
    }

    for(j = 0; j < column; j++){
        for(i = 0; i < row + 1; i++){
            if(i < row + 1 && j < column && tem->tile[i][j] == tem->tile[i + 1][j]){
                n++;
            }
        }
    }
    printf("Validation variable : %d\n", n);
    if(n == row * column - (column - 1)){
        printf("The board is solved\n");
        return 0;
    }
    free(tem);
    printf("The allocated momery 'tem' has been freed (str2state function)\n");
    return 1;
}


board* boardinitialize(state* s){
    printf("___boardinitialize_____________________________\n");
    board* boards = malloc(MAXBRDS * sizeof(board));
    printf("The initial board : %s\n", s[s_index].board);
    // Initialize board
    int i = 0, j = 0, k = 0;
    boards[boards_index].tile[0][0]= s->board[k++];
    boards[boards_index].tile[0][1] = '\0';
    for(i = 1; i < row + 1; i++){
        for(j = 0; j < column; j++){
            boards[boards_index].tile[i][j] = s->board[k++];
        }
        boards[boards_index].tile[i][column] = '\0';
    }
    // Initialize hawk
    boards[boards_index].hawk = s[s_index].board[0];
    printf("The hawk of the initial board is : %c (boards[0].hawk)\n", boards[boards_index].hawk);
    // Initialize parent_index
    boards[boards_index].parent_index = parent_index;
    printf("The index of the initial board : %d (boards[0].parent_index)\n", boards[boards_index].parent_index );
    // Initialize s_index
    boards[boards_index].s_index = s_index;
    // Initialize sloved
    boards[boards_index].solved = false;
    // Initialize unique
    boards[boards_index].unique = true;  
    // Initialize tile_arr
    for(i = 0; i < row + 1; i++){
        strcat(boards[boards_index].tile_arr, boards[boards_index].tile[i]);
    }
    printf("The initial board :\n");
    for(i = 0; i < row + 1; i++){
        printf("%s\n", boards[boards_index].tile[i]);
    }
    return boards;
}

int pushtile(int row, int column, board* boards, state* s){
    printf("___pushtile____________________________________\n");
    printf("The [%d] move\n", parent_index + 1);

    // Create tem board : copy tem from boards
    board* tem = malloc(MAXBRDS * sizeof(board));
    *tem = *boards;
    int i = 0, j = 0, k = 0, n = 0; 
    printf("The initial tem board :\n");
    for(i = 0; i < row + 1; i++){
        printf("%s\n", tem[boards_index].tile[i]);
    }
    for(k = 1; k <= column; k++){
        for(i = 0; i < row + 1; i++){
            strcpy(tem[k].tile[i], tem[boards_index].tile[i]);
        }
    }
    printf("____________________________\n");
    for(k = 0; k <= column; k++){
        printf("The tem [%d] initial board :\n", k);
        printf("The tem tile_arr : [%s]\n", tem[k].tile_arr);
        for(i = 0; i < row + 1; i++){
            printf("%s\n", tem[k].tile[i]);
        }
    }

    // push tile on tem and store back to boards
    for(k = 1; k <= column; k++){
        boards_index ++;
        // Push tile on tem 
        int curren_col = k - 1;
        char new_tile = tem[k].tile[row][curren_col];
        printf("The new_tile : %c\n", new_tile);
        for(i = row; i > 0; i--){
            tem[k].tile[i][curren_col] = tem[k].tile[i - 1][curren_col];
        }
        tem[k].tile[1][k - 1] = tem[k].tile[0][0];
        tem[k].tile[0][0] = new_tile;
        // Update tile_arr on tem 
        for(i = 0; i < row + 1; i++){
            strcat(tem[boards_index].tile_arr, tem[boards_index].tile[i]);
        }
        // Store back to boards
        for(i = 0; i < row + 1; i++){
            strcpy(boards[boards_index].tile[i], tem[k].tile[i]);
            // Update hawk on boards
            boards[k].hawk = boards[k].tile[0][0];
            // Update boards_index on boards
            boards[k].boards_index = boards_index;
            // Update parent_index on boards
            boards[k].parent_index = parent_index;
        }
        // Update tile_arr on boards
        strcpy(boards[k].tile_arr, tem[k].tile_arr);
    }

    printf("____________________________\n");
    for(k = 0; k <= column; k++){
        printf("The tem [%d] pushed board :\n", k);
        printf("The tem tile_arr : [%s]\n", tem[k].tile_arr);
        for(i = 0; i < row + 1; i++){
            printf("%s\n", tem[k].tile[i]);
        }
    }
    printf("____________________________\n");
    for(k = 0; k <= boards_index; k++){
        printf("The boards : [%d]\n", k);
        printf("The boards hawk : [%c]\n", boards[k].hawk);
        printf("The boards parent_index : [%d]\n", boards[k].parent_index);
        printf("The boards tile_arr : [%s]\n", boards[k].tile_arr);
        for(i = 0; i < row + 1; i++){
            printf("%s\n", boards[k].tile[i]);
        }
    }

    // Check if it is a solved board
    for(k = 1; k <= column; k++){
        n = 0;
        for(j = 0; j < column; j++){
            for(i = 0; i < row + 1; i++){
                if(i < row + 1 && j < column && boards[k].tile[i][j] == boards[k].tile[i + 1][j]){
                    n++;
                }
            }
        }
        printf("The tem [%d] validation variable : %d\n", k, n);
        if(n == row * column - (column - 1)){
            tem[k].solved = true;
            boards[k].solved = true;
            solved_index = boards[k].boards_index;
            printf("The board is solved, the solved_indes : [%d]\n", solved_index);
        }else{
            tem[k].solved = false;
            boards[k].solved = false;
            printf("The board is not solved\n");
        }
    }

    // If the board is solved
    if(solved_index != 0){
        int verbose = 1;
        if(verbose == 1){
            // Find the corresponding boards_index on s
            if(s[solved_index].parent_index >= 0){
                for(i = 0; i < row + 1; i++){
                    printf("%s\n", boards[solved_index].tile[i]);
                }
            }
        }
        return parent_index;

    }else{
       // If the board is not solved
        printf("The boards_index : %d\n", boards_index);
        printf("column : %d\n", column);
        printf("boards_index : %d\n", s_index);
        for(k = 1; k <= boards_index; k++){

            // Compare each tile_arr on tem with the strings on s
            for(j = 0; j <= s_index; j++){
                if(strcmp(tem[k].tile_arr, s[j].board) == 0){
                    tem[k].unique = false;
                    boards[k].unique = false;
                    printf("The board is not unique\n");
                }else{
                    tem[k].unique = true;
                    boards[k].unique = true;
                    printf("The board is unique\n");
                }
            }
        } 

        // If the baords is unique
        for(k = 1; k <= column; k++){
            // Copy into s
            if(tem[k].unique){
                s_index ++;
                // Map data between boards and s
                boards[k].s_index = s_index;
                s[k].s_index = s_index;
                s[k].boards_index = boards[k].boards_index;
                s[k].parent_index = boards[k].parent_index;
                // Copy into s
                strcpy(s[s_index].board, tem[k].tile_arr);
                printf("The new unique string [%d] on s : %s, the parent_index : [%d], The board_index : [%d], the s_index : [%d]\n", s_index, s[s_index].board, s[s_index].parent_index, s[s_index].boards_index, s[s_index].s_index);
            }
        }
        // Find the unique board on boards
        for(k = 0; k <= boards_index; k++){
            if(boards[k].unique){
                printf("The unique board [%d] on boards : %s, the parent_index : [%d], The board_index : [%d], The hawk : [%c], the s_index : [%d], solved : [%s], unique : [%s]\n", k, boards[k].tile_arr, boards[k].parent_index, boards[k].boards_index, boards[k].hawk, boards[k].s_index, boards[k].solved ? "true" : "false",boards[k].unique ? "true" : "false");
            }
        } 
        parent_index ++;
        printf("The next parent_index : [%d]\n", parent_index);
    }
}

    // Print the board if verbose is true