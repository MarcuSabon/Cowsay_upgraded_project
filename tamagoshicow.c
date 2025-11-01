#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <ctype.h>

void update () { printf ("\033[H\033[J") ;}
void gotoxy (int x ,int y ) { printf ("\033[%d;%dH",x,y);}

int etat_vache(int fitness){
if (fitness<=6 && fitness>=4){
 printf("                    ^__^               \n"  
           "                    (oo)              \n"
           "                   /(__)\\             \n"
           "                  ||  || |        \n"
           "                  ||  || |           \n"
           "                  ( 33   )\\/\\\n"
           "                   ||  ||\n"
           "                   ||  ||\n");}
else if ((fitness>=1 && fitness<=3)||(fitness>=7 && fitness<=9))
{
 printf("                    ^__^               \n"  
           "                    (@@)              \n"
           "                   /( 3)\\             \n"
           "                  ||  || |        \n"
           "                  ||  || |           \n"
           "                  ( 33   )\\/\\\n"
           "                   ||  ||\n"
           "                   ||  ||\n");}



else 
{
   printf("             ^__^                 \n"
           "             (xx)    Ɛ==3       Ɛ====3\n"
           "      Ɛ==3   (__)  Ɛ===========3   Ɛ====3     \n");
}
}


int number_lunchfood(int stock){
int c;
char term;

    do {
        printf("Veuillez entrer un nombre entre 0 et %d : ",stock);
        if (scanf("%d%c", &c, &term) != 2 || term != '\n') {
            printf("Erreur : veuillez entrer un nombre valide.\n");
            sleep(1);
            while ((term = getchar()) != '\n' && term != EOF);
            continue;
        }
    } while (c < 0 || c > 10 || stock < c);


return c;
}
int digestion(){
    time_t t;
    srand((unsigned) time(&t));
    int number;
    number = rand() % 3;
    return number;

}
int crop(){
    time_t t;
    srand((unsigned) time(&t));
    int number;
    number = rand() % 6;
    number=number-3;
    return number;

}

int stock_update(int stock,int food){
    stock=stock-food+crop();
    if (stock<=0){
        return 0;
    }
    else if (stock>10)
    {
        return 10;
    }
    else 
    {
        return stock;
    }
    
}
int fitness_update(int fitness,int food){

    fitness=fitness+food-digestion();
    if (fitness<=0){
        return 0;
    }
    else if (fitness>=10)
    {
        return 10;
    }
    else 
    {
        return fitness;
    }
}

void ajouter_score(int score) {
    FILE* fichier = fopen("score_parties.txt", "a");

    if (fichier != NULL) {
        fprintf(fichier, "Vous avez gagné une partie avec un score de %d\n", score);
        fclose(fichier);
    } else {
        printf("Le fichier ne s'est pas ouvert score_parties.txt.\n");
    }
}
int comparateur_scores(const void* a, const void* b) {
    return (*(int*)b - *(int*)a);
}

void trier_scores() {
    FILE* fichier = fopen("score_parties.txt", "r");
    if (fichier != NULL) {
        char ligne[100];
        int score;
        int scores[100];
        int nb_scores = 0;
        while (fgets(ligne, sizeof(ligne), fichier)) {
            if (sscanf(ligne, "Vous avez gagné une partie avec un score de %d", &score) == 1) {
                scores[nb_scores] = score;
                nb_scores++;
            }
        }

        fclose(fichier);

        qsort(scores, nb_scores, sizeof(int), comparateur_scores);

        fichier = fopen("score_parties.txt", "w");

        if (fichier != NULL) {
            printf("Vos records :\n");
            for (int i = 0; i < nb_scores; i++) {
                
                if (i<3){printf("%d\n", scores[i]);}

                fprintf(fichier, "Vous avez gagné une partie avec un score de %d\n", scores[i]);
            }

            fclose(fichier);
        } else {
            printf("Le fichier ne s'est pas ouvert score_parties.txt.\n");
        }
    } else {
        printf("Le fichier ne s'est pas ouvert score_parties.txt.\n");
    }
}







int main(){
    int fitness = 5;
    int stock = 5;
    int food;
    int duree_vie = 0;
    char question[2];
    while (fitness!=0 && fitness!=10){
        etat_vache(fitness);
        printf("votre stock est de : %d\n",stock);
        food = number_lunchfood(stock);
        stock=stock_update(stock,food);
        fitness=fitness_update(fitness,food);
        update();
        duree_vie+=1;
    }
    etat_vache(fitness);
    printf("vous avez fait le score de %d\n",duree_vie);
    ajouter_score(duree_vie);
    printf("Voulez vous trier vos scores ? (y or n) \n");
    scanf("%s",question);
    if (strncmp(question,"y",2)==0){
        sleep(2);
        trier_scores();
    }
    sleep(2);

}