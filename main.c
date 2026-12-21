#include<termios.h>
#include<unistd.h>
#include<stdlib.h>
#include <ctype.h>
#include <stdio.h>
#include <errno.h>

#define CTRL_KEY(k) ((k) & 0x1f)
/*** data ***/

struct termios org_term; //terminal's org config, only declaration for NOW

/*** terminal ***/

void die(const char *s) {
  perror(s);
  exit(1);
}

void disableRawMode(){
    if ( tcsetattr(STDIN_FILENO, TCSAFLUSH, &org_term) ==-1)
    die("tcsetattr");
}

void iLikeitRawpls(){
    if ( tcgetattr(STDIN_FILENO, &org_term) == -1)
    die("tcgetattr"); //now we have terminal setting and putting it under orig_termios
    atexit(disableRawMode);



    struct termios raw = org_term; 
    tcgetattr(STDIN_FILENO, &raw);

    raw.c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON);//IXON disable ctrl+s & ctrl+q, ICRNL disable 
    raw.c_oflag &= ~(OPOST);
    raw.c_cflag |= (CS8); //
    raw.c_lflag &= ~(ECHO | ICANON | ISIG | IEXTEN);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 1;

    if ( tcsetattr(STDERR_FILENO, TCSAFLUSH, &raw) == -1)
        die("tcsetattr");
}

char editorReadKey() {
  int nread;
  char c;
  while ((nread = read(STDIN_FILENO, &c, 1)) != 1) {
    if (nread == -1 && errno != EAGAIN) die("read");
  }
  return c;
}
/*** input ***/
void editorProcessKeypress() {
  char c = editorReadKey();
  switch (c) {
    case CTRL_KEY('q'):
      exit(0);
      break;
  }
}

int main(){
    iLikeitRawpls();

    char c;
    while(1) {
        editorProcessKeypress();
    }

    return 0;
}