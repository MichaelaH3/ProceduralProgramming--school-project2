#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char oznacenie;
    int cislovanie;
    char druh;
} ID;

typedef struct {
    double latitude;
    double longtitude;
} POZICIA;


typedef struct data {
    ID id;
    POZICIA pozicia;
    char typ[2];
    double hodnota;
    int cas;
    int datum;
    struct data *dalsi;
} DATA, *p_DATA;

void prikaz_n(p_DATA *head, int *pocet) {


    FILE *subor = fopen("dataloger_V2.txt", "r");  //otvorenie a kontrola suboru
    if (subor == NULL) {
        printf("Zaznamy neboli nacitane\n");
        return;
    }

    while ((*head) != NULL) {  //uvolnenie pamate, v prípade, ze zoznam existoval
        p_DATA predcha = (*head);
        *head = predcha->dalsi;
        free(predcha);
        *pocet=0;
    }
    p_DATA predcha = NULL;
    p_DATA aktualny = (*head);


    char retazec[3];                                //nacitanie dat zo suboru a v cykle vytvorenie spajaneho zoznamu
    fscanf(subor, "%s", retazec);
    while (retazec[0] == '$') {
        aktualny = malloc(sizeof(DATA));
//vytvorenie pomocnych retazcov a pomocou nich nacitanie dat do struktury
        char id_pomocny[5];
        char id_pomocny_stred[3];

        fscanf(subor, "%s", id_pomocny);
        aktualny->id.oznacenie = id_pomocny[0];
        aktualny->id.druh = id_pomocny[4];
        memcpy(id_pomocny_stred, id_pomocny + 1, 3);
        aktualny->id.cislovanie = atoi(id_pomocny_stred);

        char pozicia_pomocny[16];
        char pozicia_pomocny_lattitude[8];
        char pozicia_pomocny_longtitude[8];

        fscanf(subor, "%s", pozicia_pomocny);
        memcpy(pozicia_pomocny_lattitude, pozicia_pomocny + 1, 8);
        memcpy(pozicia_pomocny_longtitude, pozicia_pomocny + 8, 8);
        aktualny->pozicia.latitude = atof(pozicia_pomocny_lattitude);
        aktualny->pozicia.longtitude = atof(pozicia_pomocny_longtitude);


        fscanf(subor, "%s", aktualny->typ);
        fscanf(subor, "%lf", &aktualny->hodnota);
        fscanf(subor, "%d", &aktualny->cas);
        fscanf(subor, "%d", &aktualny->datum);

//zabezpecuje pridanie aktualneho, teda noveho prvku na koniec zoznamu, ak je jediným prvkom, nastavi naň ukazovatel head
        aktualny->dalsi = NULL;
        if ((*head) == NULL) {
            *head = aktualny;
        } else {
            predcha->dalsi = aktualny;
        }
        predcha = aktualny;


        (*pocet)++;
        fscanf(subor, "%s", retazec);  //nacitava znaky: $$$
    }

    printf("Nacitalo sa %d zaznamov\n", *pocet);
    fclose(subor);
}

void prikaz_v(p_DATA *head){

    if((*head)== NULL){ //kontrola ci zoznam existuje
        printf("Zoznam neobsahuje zaznamy\n");
        return;
    }
//vypis zoznamu v cykle
    int poradove_cislo = 1;

    p_DATA aktualny = *head;
    while(aktualny != NULL){
        printf("%d:\nID: %c%d%c\t%s\t%g\nPoz: +%g\t\t+%g\nDaC: %d\t\t%d\n",poradove_cislo, aktualny->id.oznacenie, aktualny->id.cislovanie, aktualny->id.druh, aktualny-> typ,aktualny->hodnota, aktualny->pozicia.latitude,aktualny->pozicia.longtitude, aktualny->datum,aktualny->cas);
        aktualny = aktualny->dalsi;
        poradove_cislo++;
    }
}

void prikaz_z(p_DATA *head,int *pocet_blokov){

    if((*head)== NULL){ //kontrola, ci zoznam existuje
        printf("Zoznam neobsahuje zaznamy\n");
        return;
    }

    int pocet_vymazanych = 0;

    char id_zmaz[5];  //nacitanie id modulu na zmazanie
    printf("Zadajte ID meracieho modulu na zmazanie:\n");
    scanf("%5s", id_zmaz);

    //vytvorenie pomocnych premmenych pre jednoduhsiu kotrolu struktury ID v strukture DATA
    char id_zmaz_oznacenie = id_zmaz[0];
    char id_zmaz_c[3];
    memcpy(id_zmaz_c, id_zmaz + 1, 3);
    int id_zmaz_cislovanie = atoi(id_zmaz_c);
    char id_zmaz_druh = id_zmaz[4];

    p_DATA aktualny = *head;
    p_DATA predcha = NULL;
    p_DATA docasny = NULL;

    while (aktualny != NULL) {  //cyklus na vymazanie zaznamov
        if (aktualny->id.oznacenie == id_zmaz_oznacenie &&
            aktualny->id.cislovanie == id_zmaz_cislovanie &&  //kontrola zhodnosti id modulu
            aktualny->id.druh == id_zmaz_druh) {
            if (predcha == NULL) {
                *head = aktualny->dalsi;    //sme na prvom prvku zoznamu - posuvame head
            } else {
                predcha->dalsi = aktualny->dalsi;   //inak "obideme" prvok ktory chceme vymazat
            }
            docasny = aktualny;
            aktualny = aktualny->dalsi;   //pomocou docasnej premennej vymazeme prvok
            free(docasny);
            pocet_vymazanych++;
            printf("Zaznam pre ID: %c%d%c bol vymazany\n",id_zmaz_oznacenie,id_zmaz_cislovanie,id_zmaz_druh);
        } else {
            predcha = aktualny;            //ak sme nenasli potrebne id, posuvame sa v zozname dalej
            aktualny = aktualny->dalsi;
        }
    }

    *pocet_blokov = *pocet_blokov-pocet_vymazanych;
}

void prikaz_r(p_DATA *head, int pocet_blokov){

    if((*head)== NULL){  //kontrola ci zoznam existuje
        printf("Zoznam neobsahuje zaznamy\n");
        return;
    }

    int c1 = 0;
    int c2 = 0;
    printf("Zadajte c1 a c2:\n");
    scanf("%d %d",&c1,&c2);

//kontrola pozicii prvkov na vymenu
    if(c1 > pocet_blokov || c2 > pocet_blokov || c1 == c2){
        return;
    }

    if(c1<1 || c2<1){
        return;
    }

    if(c1>c2){
        int doc = c1;
        c1 = c2;
        c2 = doc;
    }

    //inicializacia pomocnz=ych ukazovatelov
    p_DATA cislo1 = *head;
    p_DATA cislo2 = *head;
    p_DATA cislo1_predcha = NULL;
    p_DATA cislo2_predcha = NULL;

    p_DATA aktualny = *head;

//priradenie ukazovatel na spravne miesta
    for(int i = 1; i<= c2; i++){
        if(i == c1 - 1){
            cislo1_predcha = aktualny;
        }
        if(i == c1){
            cislo1 = aktualny;
        }
        if(i == c2 -1){
            cislo2_predcha = aktualny;
        }
        if(i == c2){
            cislo2 = aktualny;
        }
        aktualny = aktualny -> dalsi;
    }

//vymena prvkov
    if (cislo1_predcha != NULL) {
        cislo1_predcha->dalsi = cislo2;   //kontroluje ci vymienany prvok je na zaciatku zoznamu
    } else {
        *head = cislo2;
    }

    cislo2_predcha->dalsi = cislo1;
    p_DATA docasny = cislo1->dalsi;
    cislo1->dalsi = cislo2->dalsi;
    cislo2->dalsi = docasny;

}

void prikaz_p(p_DATA *head, int *pocet_blokov){

    /*if((*head)== NULL){  //kontrola ci zoznam existuje
        printf("Zoznam neobsahuje zaznamy\n");
        return;
    }*/
    int c1 = 0;
    printf("Zadajte c1:\n");  //nacitanie pozicie pridania
    scanf("%d", &c1);

    if (c1 > *pocet_blokov || c1 < 1) {   //pripad pre pridavane na koniec zoznamu
        c1 = (*pocet_blokov) + 1;
    }

    int cislo = c1;
    char id[5];
    char pozicia[16];

    //alokovanie a zapis do noveho zaznamu pre pridanie do spajaneho zoznamu
    p_DATA novy_zaznam = NULL;
    novy_zaznam = malloc(sizeof(DATA));

    printf("Zadajte udaje pre novy zaznam:\n");
    scanf("%s", id);
    scanf("%s", pozicia);
    scanf("%s", novy_zaznam->typ);
    scanf("%lf", &novy_zaznam->hodnota);
    scanf("%d", &novy_zaznam->cas);
    scanf("%d", &novy_zaznam->datum);

    char id_pomocny_stred[3];
    novy_zaznam->id.oznacenie = id[0];
    novy_zaznam->id.druh = id[4];
    memcpy(id_pomocny_stred, id + 1, 3);
    novy_zaznam->id.cislovanie = atoi(id_pomocny_stred);

    char pozicia_pomocny_lattitude[8];
    char pozicia_pomocny_longtitude[8];
    memcpy(pozicia_pomocny_lattitude, pozicia + 1, 8);
    memcpy(pozicia_pomocny_longtitude, pozicia + 8, 8);
    novy_zaznam->pozicia.latitude = atof(pozicia_pomocny_lattitude);
    novy_zaznam->pozicia.longtitude = atof(pozicia_pomocny_longtitude);

    novy_zaznam->dalsi = NULL;
//pridanie zaznamu na konkretnu poziciu v spajanom zozname

    if (cislo == 1) {  //pridanie na zaciatok
        novy_zaznam->dalsi = *head;
        *head = novy_zaznam;
    }
    else if(cislo == (*pocet_blokov+1)){    //pridanie na koniec
        p_DATA aktualny = *head;

        for (int i = 1; i < cislo; i++) {
            if (i == (*pocet_blokov)) {
                aktualny ->dalsi = novy_zaznam;
                novy_zaznam -> dalsi = NULL;
            }
            aktualny = aktualny->dalsi;
        }
    }
    else {                //pridanie niekde do stredu zoznamu
        p_DATA aktualny = *head;
        p_DATA predcha = NULL;

        for (int i = 1; i <= cislo; i++) {
            if (i == cislo) {
                predcha->dalsi = novy_zaznam;
                novy_zaznam->dalsi = aktualny;
            }
            predcha = aktualny;
            aktualny = aktualny->dalsi;
        }
    }
    (*pocet_blokov)++;
}

void prikaz_u(p_DATA *head, int pocet_blokov){

    if((*head)== NULL){  //kontrola ci zoznam existuje
        printf("Zoznam neobsahuje zaznamy\n");
        return;
    }
//usporiadanie zoznamu na principe bubble sort
    int kontrola = 1;

    while(kontrola == 1){
        kontrola = 0;
        p_DATA aktualny = *head;
        p_DATA predcha = NULL;
        for(int i = 1; i<= pocet_blokov-1; i++){
             if(aktualny -> datum > aktualny -> dalsi ->datum){
                 p_DATA docasny = aktualny ->dalsi;
                 if(predcha == NULL){
                    *head = docasny;
                    aktualny ->dalsi = docasny ->dalsi;
                    docasny ->dalsi = aktualny;
                 }
                 else{
                     predcha ->dalsi = docasny;
                     aktualny->dalsi = docasny->dalsi;
                     docasny->dalsi = aktualny;
                 }
                 kontrola = 1;
                 break;
             }
             if(aktualny -> datum == aktualny -> dalsi ->datum){
                 if(aktualny -> cas > aktualny -> dalsi ->cas){
                     p_DATA docasny = aktualny ->dalsi;
                     if(predcha == NULL){
                         *head = docasny;
                         aktualny ->dalsi = docasny ->dalsi;
                         docasny ->dalsi = aktualny;
                     }
                     else{
                         predcha ->dalsi = docasny;
                         aktualny->dalsi = docasny->dalsi;
                         docasny->dalsi = aktualny;
                     }
                     kontrola = 1;
                     break;
                 }
             }
             predcha = aktualny;
             aktualny = aktualny ->dalsi;
        }
    }

    printf("Spajany zoznam bol usporiadany\n");
}

int main() {
    printf("Zadajte prikaz: \n");
    char prikaz;
    scanf(" %c", &prikaz);

    p_DATA head = NULL;
    int pocet = 0;


    while (prikaz != '0') {
        switch (prikaz) {
            case 'v':
                prikaz_v(&head);
                break;
            case 'n':
                prikaz_n(&head, &pocet);
                break;
            case 'z':
                prikaz_z(&head, &pocet);
                break;

            case 'r':
                prikaz_r(&head, pocet);
                break;

            case 'p':
                prikaz_p(&head, &pocet);
                break;

            case 'u':
                prikaz_u(&head,pocet);
                break;

            case 'k':
                if(head != NULL){
                    while ((head) != NULL) {
                        p_DATA predchadzajuci = head;
                        head = predchadzajuci->dalsi;
                        free(predchadzajuci);
                    }
                }
                return 0;
        }
        printf("Zadajte prikaz: \n");
        scanf(" %c", &prikaz);
    }
}