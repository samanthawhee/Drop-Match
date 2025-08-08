// Change this file in any way you like
// Do not alter driver.c / Makefile / md.h
#pragma once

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
extern int row, column, element_index, row_index, column_index;
extern int parent_index,board_index, child_index, steps, redundant;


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


#include "md.h"
