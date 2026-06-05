#include <stddef.h>
#include <stdio.h>
#include <ncurses.h>
#include <stdlib.h>
#include <string.h>

void init_colors();
FILE *open_file();
char *read_file(FILE *stream);
void render_scr(char *img);

enum colors {
    BLACK,
    WHITE,
    RED,
    GREEN,
    BLUE,
    YELLOW,
    CYAN,
    MAGENTA,
    SYS_NEUTRAL,
    SYS_ERROR,
};

int main(){
    initscr();
    cbreak();
    curs_set(2);
    if(has_colors()) {
        start_color();
        init_colors();
        attron(COLOR_PAIR(SYS_NEUTRAL));
    }
    FILE *img = open_file();
    char *input = read_file(img);
    render_scr(input);
    getch();

    //TODO: get to the end of the screen and write the possible commands:
    //O - Load File    Q - Quit
    //TODO: if there's a color that you dont recognize, show it as white
    endwin();
    return EXIT_SUCCESS;
}

void init_colors(){
    init_pair(BLACK, COLOR_BLACK, COLOR_BLACK);
    init_pair(WHITE, COLOR_WHITE, COLOR_WHITE);
    init_pair(RED, COLOR_RED, COLOR_RED);
    init_pair(GREEN, COLOR_GREEN, COLOR_GREEN);
    init_pair(BLUE, COLOR_BLUE, COLOR_BLUE);
    init_pair(YELLOW, COLOR_YELLOW, COLOR_YELLOW);
    init_pair(CYAN, COLOR_CYAN, COLOR_CYAN);
    init_pair(MAGENTA, COLOR_MAGENTA, COLOR_MAGENTA);
    init_pair(SYS_NEUTRAL, COLOR_WHITE, COLOR_BLACK);
    init_pair(SYS_ERROR, COLOR_RED, COLOR_BLACK);
}

FILE *open_file(){
    FILE *file;
    char input[1024];
    //short val = 0xff; //How to store hex values
    do{
        attroff(COLOR_PAIR(SYS_ERROR));
        attron(COLOR_PAIR(SYS_NEUTRAL));
        printw("Please Enter the filename: ");
        scanw("%s", input);
        file = fopen(input, "r");
        clear();
        if(!file){
            attroff(COLOR_PAIR(SYS_NEUTRAL));
            attron(COLOR_PAIR(SYS_ERROR));
            printw("File not found.\n");
        }
    }while(!file);
    return file;
}

char *read_file(FILE *stream){
    char *buffer = malloc(1024UL);
    char input;
    size_t position = 0;
    size_t toIncrement;
    for(;;){
        toIncrement = fread(&input, 1UL, 1UL, stream);
        if(!toIncrement || position == 1023UL){
            fclose(stream);
            return buffer;
        }
        position += toIncrement;
        buffer[position - 1] = input;
    }
}

void render_scr(char *img){
    attroff(COLOR_PAIR(SYS_NEUTRAL));
    curs_set(0);
    noecho();
    for(size_t i = 0, l = strlen(img); i < l; i++){
        if(i){
            attroff(COLOR_PAIR(img[i - 1] - '0'));
        }
        if(img[i] == '\n'){
            printw("\n");
            continue;
        }
        attron(COLOR_PAIR(img[i] - '0'));
        printw(" ");
    }
    free(img);
}
