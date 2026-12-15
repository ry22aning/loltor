#include<termios.h>
#include<unistd.h>
#include<stdlib.h>
#include <ctype.h>
#include <stdio.h>

struct termios org_term; //terminal's org config, only declaration for NOW
void disableRawMode(){
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &org_term);
}

void iLikeitRawpls(){
    tcgetattr(STDIN_FILENO, &org_term); //now we have terminal setting and putting it under orig_termios
    atexit(disableRawMode);

    struct termios raw = org_term; 
    tcgetattr(STDIN_FILENO, &raw);

    raw.c_iflag &= ~(ICRNL | IXON); //IXON disable ctrl+s & ctrl+q, ICRNL disable 
    raw.c_lflag &= ~(ECHO | ICANON | ISIG | IEXTEN);

    tcsetattr(STDERR_FILENO, TCSAFLUSH, &raw);
}

int main(){
    iLikeitRawpls();

    char c;
    while(read(STDIN_FILENO, &c, 1) == 1 && c != 'q'){
        if(iscntrl(c)){ //tests for control character
            printf("%d\n", c);
        }
        else{
            printf("%d ('%c)\n", c,c);
        }
    }

    return 0;
}