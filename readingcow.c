#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>




void update () { printf ("\033[H\033[J") ;}
void gotoxy (int x ,int y ) { printf ("\033[%d;%dH",x,y);}



int main(int argc, char *argv[]) {
    char texte[100]={0} ;
    int i=0;
    char trait[100]={'_','_','_'};
    FILE *fp= fopen(argv[1], "r");
    char c[2];
    while (fgets(c, 2, fp) != NULL) {
    update();
    printf("  %s                               \n"  
           " <%s   >                  \n"
           " <%s>                          \n"
           "                \\\\                                \n"
           "                  \\\\            \n"
           "                    \\\\     ^__^                 \n"
           "                      \\\\   (oo) \\________\n"
           "                           (__)\\         )\\/\\\n"
           "                            %c   || ----w |\n"
           "                                ||      ||\n"
           "                                            \n"
           "                                              \n",trait,texte,trait,c[0]);
           texte[i]= c[0];
           trait[i+2]='_';
           i++;
           sleep(1);
        } 
    texte[i] = '\0';
    fclose(fp);
    return 0;   
}