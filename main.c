#include <stdio.h>

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <time.h>
#include <windows.h>

// Initialisation des variables globales


#define NUM_STRINGS 24
struct tresors
{
    char nom;
    int statut;
    int joueur;
};


int nbjoueur();

struct bloc // Tuile constituée d'un bloc de 3*3
{
    int A[3];           //1e ligne de 3 colonnes
    int B[3];           //2e ligne
    int C[3];           //3e ligne
    int Orientation;    //orientation de la tuile par rapport à la tuile classique
    char Type;       //type de tuiles(l,t,i)
};
struct joueur// information sur les pions joueurs
{
    int ligne;
    int colonne;
    int couleur_fond;
    int couleur_texte;
    int charactere;
};
struct piece // tableau des jetons et tresor
{
    int situation;              // 1 = sur le plateau, sinon identifiant du joueur (3, 4, 5, 6)
    int couleur_fond;
    int couleur_texte;
    int charactere;           // affichage de la piece (si spécifique)
};

//TUILES CLASSIQUES
struct bloc L = {{1,0,1},{1,0,0},{1,1,1},0,'L'};
struct bloc T = {{1,1,1},{0,0,0},{1,0,1},0,'T'};
struct bloc I = {{1,0,1},{1,0,1},{1,0,1},0,'I'};

//CONFIGURATION POSSIBLE TUILES EN L
struct bloc LHD = {{1,0,1},{1,0,0},{1,1,1},0,'L'};
struct bloc LBD = {{1,1,1},{1,0,0},{1,0,1},1,'L'};
struct bloc LBG = {{1,1,1},{0,0,1},{1,0,1},2,'L'};
struct bloc LHG = {{1,0,1},{0,0,1},{1,1,1},3,'L'};


//CONFIGURATION POSSIBLE TUILES EN T
struct bloc TB  = {{1,1,1},{0,0,0},{1,0,1},0,'T'};
struct bloc TG  = {{1,0,1},{0,0,1},{1,0,1},1,'T'};
struct bloc TH  = {{1,0,1},{0,0,0},{1,1,1},2,'T'};
struct bloc TD  = {{1,0,1},{1,0,0},{1,0,1},3,'T'};


//CONFIGURATION POSSIBLE TUILES EN I
struct bloc IV


        = {{1,0,1},{1,0,1},{1,0,1},0,'I'};
struct bloc IH  = {{1,1,1},{0,0,0},{1,1,1},1,'I'};

struct bloc Vide= {{2,2,2},{2,2,2},{2,2,2},0,'V'};

// CHOIX DES COULEURS D'AFFICHAGE
const int COULEUR_FOND_MUR=8;
const int COULEUR_FOND_CHEMIN=14;
const int COULEUR_TEXTE_MUR=2;
const int COULEUR_TEXTE_TRESOR=0;
const int COULEUR_JOUEUR_1=4;
const int COULEUR_JOUEUR_2=10;
const int COULEUR_JOUEUR_3=9;
const int COULEUR_JOUEUR_4=14;
const int COULEUR_TEXTE_VIDE=6;
const int COULEUR_FOND_JOUEUR=0;

int ligne1 = 1;
int col1 = 1;
int ligne2 = 1;
int col2 = 19;
int ligne3 = 19;
int col3 = 1;
int ligne4 = 19;
int col4 = 19;

struct bloc rotation(struct bloc tuile)     //effectuer une rotation de la carte dans le sens horraire
{
    struct bloc retour=tuile;
    if (retour.Type == 'L')
    {
        switch (retour.Orientation)
        {
            case 0:
                retour = LBD;
                break;
            case 1:
                retour = LBG;
                break;
            case 2:
                retour = LHG;
                break;
            case 3:
                retour = LHD;
                break;

        }
    }
    else if (retour.Type== 'I')
    {
        switch (retour.Orientation)
        {
            case 0:
                retour = IH;
                break;
            case 1:
                retour = IV;
                break;
        }
    }
    else if (retour.Type == 'T')
    {
        switch (retour.Orientation)
        {
            case 0:
                retour = TG;
                break;
            case 1:
                retour = TH;
                break;
            case 2:
                retour = TD;
                break;
            case 3:
                retour = TB;
                break;

        }
    }
    retour.B[1] = tuile.B[1];//conserver le trésor ou le pions sur la carte
    return retour;
}

struct bloc orientation_tuile(struct bloc tuile, int nbre_rotation) //effectuer une rotation de la carte dans le sens horraire
{
    struct bloc retour=tuile;
    for (int j=0;j<nbre_rotation;j++)
    {
        retour = rotation(tuile);
    }
    return retour;
}

void Color(int couleurDuTexte,int couleurDeFond) // fonction d'affichage de couleurs
{
    HANDLE H = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(H, couleurDeFond * 16 + couleurDuTexte);
}

void print_ligne_bloc(struct bloc ligne , int lc, struct piece jetons[30])//lc= ligne colonne affiche ligne par ligne de chaque bloc
{

    for(int i=0;i<3;i++)
    {
        switch (lc)
        {
            case 0 :
                Color( jetons[ligne.A[i]].couleur_texte, jetons[ligne.A[i]].couleur_fond);
                if(ligne.A[i]==1)
                {
                    printf("%c%c%c", jetons[ligne.A[i]].charactere,jetons[ligne.A[i]].charactere,jetons[ligne.A[i]].charactere);
                }
                else
                {
                    printf(" %c ", jetons[ligne.A[i]].charactere);
                }
                break;
            case 1:
                Color( jetons[ligne.B[i]].couleur_texte, jetons[ligne.B[i]].couleur_fond);
                if(ligne.B[i]==1)
                {
                    printf("%c%c%c", jetons[ligne.B[i]].charactere,jetons[ligne.B[i]].charactere,jetons[ligne.B[i]].charactere);
                }
                else
                {
                    if (jetons[ligne.B[i]].situation==1)
                    {
                        printf(" %c ", jetons[ligne.B[i]].charactere);
                    }
                    else
                    {
                        printf("   ");
                    }
                }
                break;
            case 2 :
                Color( jetons[ligne.C[i]].couleur_texte, jetons[ligne.C[i]].couleur_fond);
                if(ligne.C[i]==1)
                {
                    printf("%c%c%c", jetons[ligne.C[i]].charactere,jetons[ligne.C[i]].charactere,jetons[ligne.C[i]].charactere);
                }
                else
                {
                    printf( " %c ", jetons[ligne.C[i]].charactere);
                }
                break;
        }
        Color( 15,0);
    }
    Color( 15,0);
}

struct bloc verif_presence_joueur(struct bloc bloc_initial, struct joueur joueurs[4], int x, int y, int ligne, int nb_joueur) //
{
    x=x*3+ligne;
    y=y*3;
    struct bloc retour = bloc_initial;
    for(int colonne_bloc=0;colonne_bloc<3;colonne_bloc++)
    {
        for(int i=0;i<nb_joueur;i++)
        {
            if ((joueurs[i].ligne==x)&&(joueurs[i].colonne==y+colonne_bloc))
            {
                switch (ligne)
                {
                    case 0 :
                        retour.A[colonne_bloc]=i+3;
                        break;
                    case 1 :
                        retour.B[colonne_bloc]=i+3;
                        break;
                    case 2 :
                        retour.C[colonne_bloc]=i+3;
                        break;
                }
            }
        }
    }
    return retour;
}

void print_ligne_plateau(struct bloc L[7][7], int ligne_p, struct piece jetons[30], struct joueur joueurs[4], int nb_joueur)//affiche une ligne correspodant à la ligne des 7 blocs
{
    char C;
    struct bloc bloc_2_print;
    for (int ligne_carre=0;ligne_carre<3;ligne_carre++)
    {

        for(int colonne_plateau=0;colonne_plateau<7;colonne_plateau++)
        {
            bloc_2_print = verif_presence_joueur(L[ligne_p][colonne_plateau], joueurs, ligne_p,colonne_plateau,ligne_carre, nb_joueur);
            print_ligne_bloc(bloc_2_print,ligne_carre, jetons);
        }
        printf("\033[0;0m");
        if (ligne_carre==1)
        {
            if (ligne_p%2==1)
            {
                printf("< %i", ligne_p+1);            // si ligne "insérable" on l'indique avec une fleche
            }
        }
        else
        {
            printf("   ");
        }
        printf("\n");
        if (ligne_carre==0&&(ligne_p%2==1))
        {
            printf("%i >", ligne_p+1); // affichage de l'entete de la ligne  // si ligne "insérable" on l'indique avec une fleche
        }
        else
        {
            printf("   ");
        }
    }
}

void print_bloc (struct bloc tuile, struct piece jetons[30])//
{
    for (int nbre_ligne=0;nbre_ligne<3;nbre_ligne++)
    {
        print_ligne_bloc(tuile,nbre_ligne,jetons);
        printf("\n");

    }
}

void init_tresor(struct bloc p[7][7]) // placement des trésors pour les tuiles fixes
{
    int tresor=7;
    for(int ligne = 0;ligne < 7;ligne=ligne+2)
    {
        for (int colonne = 0; colonne < 7; colonne=colonne+2)
        {
            if(ligne==0&&colonne==0)
            {
                p[ligne][colonne].B[1]=0;
            }
            else if (ligne==6&&colonne==0)
            {
                p[ligne][colonne].B[1]=0;
            }
            else if (ligne==0&&colonne==6)
            {
                p[ligne][colonne].B[1]=0;
            }
            else if (ligne==6&&colonne==6)
            {
                p[ligne][colonne].B[1]=0;
            }
            else
            {
                p[ligne][colonne].B[1] = tresor;
                tresor++;
            }
        }
    }
}

struct bloc pioche_tuiles(int nbre_restant_pioche, struct bloc p[34]) //pioche aléatoirement une tuile parmis les tuiles disponibles
{
    int i = rand() %nbre_restant_pioche;    // index aleatoire de la tuile à piocher
    struct bloc retour = p[i];              // tuile piochee

    // On enleve la tuile piochée de la pioche et l'on décale les suivantes vers la gauche pour le prochain tirage
    for( int j=i;j<nbre_restant_pioche;j++)
    {
        p[j]=p[j+1];
    }

    return retour;                          //retourne la tuile piochée
}

struct bloc placement_tuiles_debut_partie(struct bloc p[7][7])   // placement aléatoire initial des tuiles sur le plateau
{
    /////// construction de la pioche ////////
    // initialisation des variables
    int i=0;                            // variable de parcours du plateau
    int compteur_tresor=19;              // variable de parcours des trésors
    struct bloc pioche_aleatoire[34];   // pioche des tuiles

    // mise dans la pioche des tuiles en forme de L avec ou sans trésor
    for (i=0;i<16;i++)
    {
        pioche_aleatoire[i]=orientation_tuile(L,rand() % 4);
        if (i<6)
        {
            pioche_aleatoire[i].B[1] = compteur_tresor++;
        }
    }
    // mise dans la pioche des tuiles en forme de T avec trésor
    for (i=16;i<22;i++)
    {
        pioche_aleatoire[i]=orientation_tuile(T, rand() % 4);
        pioche_aleatoire[i].B[1] = compteur_tresor++;
    }
    // mise dans la pioche des tuiles en forme de I
    for (i=22;i<34;i++)
    {
        pioche_aleatoire[i]=orientation_tuile(I, rand() % 4);
    }

    //positionnement des tuiles aléatoire
    for(int k = 0;k < 7;k++) {
        for (int l = 0; l < 7; l++) {
            if ((k%2==1)||(l%2==1)) // on ne place pas les tuiles sur les emplacements initiaux fixes
            {
                p[l][k]= pioche_tuiles(i, pioche_aleatoire);
                i--;
            }
        }
    }
    return pioche_aleatoire[0];
}

void init_jetons(struct piece jetons[32], struct joueur joueurs[4])//
{

    // CHEMIN

    jetons[0].situation = 1;
    jetons[0].couleur_fond = COULEUR_FOND_CHEMIN;
    jetons[0].couleur_texte = COULEUR_TEXTE_VIDE;
    jetons[0].charactere = 32;
    // MUR
    jetons[1].situation = 1;
    jetons[1].couleur_fond = COULEUR_FOND_MUR;
    jetons[1].couleur_texte = COULEUR_TEXTE_MUR;
    jetons[1].charactere = 178;

    // JOUEURS

    joueurs[0].ligne = ligne1;
    joueurs[0].colonne = col1;
    joueurs[0].couleur_fond = COULEUR_FOND_JOUEUR;
    joueurs[0].couleur_texte = COULEUR_JOUEUR_1;
    joueurs[0].charactere = 03;

    joueurs[1].ligne = ligne2;
    joueurs[1].colonne = col2;
    joueurs[1].couleur_fond = COULEUR_FOND_JOUEUR;
    joueurs[1].couleur_texte = COULEUR_JOUEUR_2;
    joueurs[1].charactere = 05;

    joueurs[2].ligne = ligne3;
    joueurs[2].colonne = col3;
    joueurs[2].couleur_fond = COULEUR_FOND_JOUEUR;
    joueurs[2].couleur_texte = COULEUR_JOUEUR_3;
    joueurs[2].charactere = 06;

    joueurs[3].ligne = ligne4;
    joueurs[3].colonne = col4;
    joueurs[3].couleur_fond = COULEUR_FOND_JOUEUR;
    joueurs[3].couleur_texte = COULEUR_JOUEUR_4;
    joueurs[3].charactere = 04;

    jetons[3].situation = 1;
    jetons[3].couleur_fond = COULEUR_FOND_JOUEUR;
    jetons[3].couleur_texte = COULEUR_JOUEUR_1;
    jetons[3].charactere = 03;

    jetons[4].situation = 1;
    jetons[4].couleur_fond = COULEUR_FOND_JOUEUR;
    jetons[4].couleur_texte = COULEUR_JOUEUR_2;
    jetons[4].charactere = 05;

    jetons[5].situation = 1;
    jetons[5].couleur_fond = COULEUR_FOND_JOUEUR;
    jetons[5].couleur_texte = COULEUR_JOUEUR_3;
    jetons[5].charactere = 06;

    jetons[6].situation = 1;
    jetons[6].couleur_fond = COULEUR_FOND_JOUEUR;
    jetons[6].couleur_texte = COULEUR_JOUEUR_4;
    jetons[6].charactere = 04;
    for (int i=7;i<32;i++)
    {
        jetons[i].situation = 1;//sur le plateau
        jetons[i].couleur_fond = COULEUR_FOND_CHEMIN;
        jetons[i].couleur_texte = COULEUR_TEXTE_TRESOR;
        jetons[i].charactere = 65-7+i;//affiche une lettre différente pour chaque trésor
    }

}

struct bloc init_plateau(struct bloc plateau[7][7], struct piece jetons[30], struct joueur joueurs[4], struct bloc tuile_libre)//
{// initialisation du plateau de jeu avec les tuiles fixes
    plateau[0][0] = LBD;
    plateau[0][2] = TB;
    plateau[0][4] = TB;
    plateau[0][6] = LBG;
    plateau[2][0] = TD;
    plateau[2][2] = TD;
    plateau[2][4] = TB;
    plateau[2][6] = TG;
    plateau[4][0] = TD;
    plateau[4][2] = TG;
    plateau[4][4] = TG;
    plateau[4][6] = LBG;
    plateau[6][0] = LHD;
    plateau[6][2] = TH;
    plateau[6][4] = TH;
    plateau[6][6] = LHG;
    // initialisation des murs, chemins, trésors et jetons joueurs
    init_jetons(jetons, joueurs);
    // placement des tuiles sur le plateau
    tuile_libre = placement_tuiles_debut_partie(plateau);
    // initialisation des emplacements des trésors sur les tuiles du plateau
    init_tresor(plateau);
    return tuile_libre;
}

int get_case(struct bloc tuile, int ligne, int colonne)//récupère la valeur de la case testée
{
    int retour;
    switch (ligne)
    {
        case 0:
            retour = tuile.A[colonne];
            break;
        case 1:
            retour = tuile.B[colonne];
            break;
        case 2:
            retour = tuile.C[colonne];
            break;
            break;
    }
    return retour;//renvoie la valeur de la case testée

}

int move_joueur (struct bloc plateau[7][7], struct joueur JOUEUR[4], int id, int direction)//
{
    int ligne_plateau_dest = JOUEUR[id].ligne / 3;//dest=destination,id = identifiant
    int ligne_tuile_dest = JOUEUR[id].ligne % 3;
    int colonne_plateau_dest = JOUEUR[id].colonne / 3;
    int colonne_tuile_dest = JOUEUR[id].colonne % 3;
    int joueur_ligne = JOUEUR[id].ligne;
    int joueur_colonne = JOUEUR[id].colonne;
    int retour = 0;
    switch (direction) {
        case 6://droite
            joueur_colonne = JOUEUR[id].colonne + 1;
            break;
        case 2:
            joueur_ligne = JOUEUR[id].ligne + 1;
            break;
        case 4:
            joueur_colonne = JOUEUR[id].colonne - 1;
            break;
        case 8:
            joueur_ligne = JOUEUR[id].ligne - 1;
            break;
    }
    ligne_plateau_dest = joueur_ligne / 3;
    ligne_tuile_dest = joueur_ligne % 3;
    colonne_plateau_dest = joueur_colonne / 3;
    colonne_tuile_dest = joueur_colonne % 3;
    if ((ligne_plateau_dest > 6) || (ligne_plateau_dest < 0) || (colonne_plateau_dest < 0) ||
        (colonne_plateau_dest > 6)) {
        retour = 1;
    }
    else
    {
        retour=get_case(plateau[ligne_plateau_dest][colonne_plateau_dest], ligne_tuile_dest, colonne_tuile_dest);
        if ( retour != 1)
        {
            JOUEUR[id].ligne = joueur_ligne;
            JOUEUR[id].colonne = joueur_colonne;
        }
    }
    return retour;
}

char DELIMITEUR_MENU = '*';

void gotoligcol( int lig, int col ) {

// ressources

    COORD mycoord;

    mycoord.X = col;

    mycoord.Y = lig;

    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), mycoord);
}

void print_ligne_menu(int largeur, char s[], char justification)
{
    int nb_car_gauche;
    Color(15,0);
    printf("%c", DELIMITEUR_MENU);
    if (justification=='G') // centré à gauche
    {
        nb_car_gauche=1;
    }
    else if (justification=='C') // centré
    {
        nb_car_gauche = largeur/2-strlen(s)/2-strlen(s)%2;
    }
    else                    // à droite
    {
        nb_car_gauche = largeur - strlen(s) - 2;
    }
    for(int i=0;i<nb_car_gauche;i++)
    {
        printf(" ");
    }
    printf("%s", s);
    int nb_car_droite = largeur - nb_car_gauche - strlen(s) -2;
    for(int i=0;i<nb_car_droite;i++)
    {
        printf(" ");
    }
    Color(15,0);
    printf("%c", DELIMITEUR_MENU);

}

void print_titre_menu(int largeur, char s[], int x, int y)
{
    gotoligcol( x, y );
    Color(15,0);
    if (largeur==0)
    {
        largeur = strlen(s) + 2;
    }
    for(int i=0;i<largeur;i++)
    {
        printf("*");
    }
    gotoligcol( x+1, y );
    print_ligne_menu(largeur, s, 'C');
    gotoligcol( x+2, y );
    for(int i=0;i<largeur;i++)
    {
        printf("*");
    }
}

int get_first_carte_tresor(int joueur, struct tresors tab[24])
{
    int retour=0;
    int i=0;
    do
    {
        if((tab[i].joueur==joueur)&&(tab[i].statut==0))
        {
            retour=i;
            i=24;
        }
        i++;
    }while((i<24) && (retour==0));
    return retour;
};

void get_jetons_joueur(struct tresors tab[24], int nb_joueurs, int numero_joueur)
{
    int modulo;
    switch (nb_joueurs)
    {
        case 2 :
        {
            modulo = 12;
            break;
        }
        case 3 :
        {
            modulo = 8;
            break;
        }
        case 4 :
        {
            modulo = 6;
            break;
        }

    }
    for (int j = numero_joueur * modulo; j <  (numero_joueur+1) * modulo; j++)
    {
        // printf(tab[j]);
        // printf("\n");
        if (tab[j].statut==1) // pris
        {
            printf("%c", tab[j].nom);
        }
        else
        {
            printf(" ");
        }

        if (nb_joueurs>2) {printf(" ");}
        if (nb_joueurs>3) {printf(" ");}
    }
}

/*int get_tresors_joueur(int joueur, struct bloc p[7][7],struct piece jetons[32]) // imprime les trésors récupérés par le joueur et en renvoie le nb
{
    int retour = 0;
    for (int ligne_tuile = 0; ligne_tuile < 7; ligne_tuile++) {
        for (int colonne_tuile = 0; colonne_tuile < 7; colonne_tuile++) {
            if ((p[ligne_tuile][colonne_tuile].B[1] >= 6) // case contenant un trésor//
                && (jetons[p[ligne_tuile][colonne_tuile].B[1]].situation ==
                    joueur + 3)) // ce tresor a été ramassé par le joueur i
            {
                printf("%c", jetons[p[ligne_tuile][colonne_tuile].B[1]].charactere);
                retour++;
            }
        }
    }
    return retour;
}*/

void init_deck_joueurs(struct tresors tab[24], int nb_joueur)
{
    int size = 24;
    ///// melange du tableau ////
    if (size > 1)
    {
        int i;
        for (i = 0; i < size - 1; i++)
        {
            int j = rand() % size;
            struct tresors temp = tab[j];
            tab[j] = tab[i];
            tab[i] = temp;
        }
    }
    for (int i=0;i < size - 1; i++) // on affecte au joueur
    {
        switch (nb_joueur)
        {
            case 2:
            {
                if (i>11)
                {
                    tab[i].joueur = 1;
                }
                break;
            }
            case 3:
            {
                if (i < 8)
                {
                    break;
                }
                if (i < 16)
                {
                    tab[i].joueur = 1;
                    break;
                }
                tab[i].joueur = 2;
                break;
            }
            case 4:
            {
                if (i<6)
                {
                    break;
                }
                if (i<12)
                {
                    tab[i].joueur = 1;
                    break;
                }
                if (i<18)
                {
                    tab[i].joueur = 2;
                    break;
                }
                tab[i].joueur=3;
                break;
            }
        }
    }
}

void print_decks_joueurs(struct bloc p[7][7], struct piece jetons[32], int n, struct tresors tab[24], int nb_joueurs) // impression du deck des joueurs
{
    print_titre_menu(44, "DECKS DES JOUEURS", 2, 84);
    printf("\n");
    print_titre_menu(0, " JOUEURS  *        CARTES TRESORS        *  JETONS TRESORS   ", 5, 75);
    char *s;
    int nb_tresors = 0;
    int test = 2;

    for (int i = 0; i < nb_joueurs; i++)
    {
        Color( jetons[i+3].couleur_texte, jetons[i+3].couleur_fond);
        gotoligcol(8+i,75);
        printf("* JOUEUR %c *  ", jetons[i+3].charactere);

        for (int j = i * n; j < n + i * n; j++)
        {
            // printf(tab[j]);
            // printf("\n");
            if (tab[j].statut==0) // pas encore pris
            {
                printf(" %c", tab[j].nom);
            }
            else
            {
                printf("  ");
            }

            if (nb_joueurs>2) {printf(" ");}
            if (nb_joueurs>3) {printf(" ");}
        }

        printf("    * ");

        //ajouter le get jetons
        get_jetons_joueur(tab, nb_joueurs,i);
        /*
        nb_tresors = get_tresors_joueur(i, p, jetons);
        for (int j = 0; j < (17 - nb_tresors); j++) {
            printf(" ");
        }
         */
        if (nb_joueurs==2) {printf("      ");}
        if (nb_joueurs==3) {printf("  ");}

        printf("*");
    }
    Color(15,0);

    gotoligcol(8+nb_joueurs,75);
    for (int i = 0; i < 63; i++) {
        printf("*");
    }

    gotoligcol(30,4);
}

void print_entete_plateau() // affiche les colonnes mobiles avant le plateau
{
    printf("    ");
    // affichage entetes
    for (int i = 1; i < 8; i++) {
        if (i % 2 == 0) {
            printf("   %i     ", i);
        } else {
            printf("         ");
        }
    }
    printf("\n   ");

    for (int i = 1; i < 8; i++) {
        if (i % 2 == 0) {
            printf("    v");
        } else {
            printf("     ");
        }
        printf("    ");
    }
}

void print_pied_plateau()   //  affiche les colonnes mobiles apres le plateau
{
    // affichage entetes
    for (int i = 1; i < 8; i++) {
        if (i % 2 == 0) {
            printf("    ^");
        } else {
            printf("     ");
        }
        printf("    ");
    }
    printf("\n   ");
    for (int i = 1; i < 8; i++) {
        if (i % 2 == 0) {
            printf("    %i    ", i);
        } else {
            printf("         ");
        }
    }
}


void print_plateau(struct bloc plateau[7][7], struct joueur joueurs[4], struct piece jetons[30],struct bloc tuile_libre, int n, struct tresors tab[24], int nb_joueurs)
{
    system("CLS");
    print_entete_plateau();
    printf("\n   ");
    // Affichage du plateau
    for (int ligne_plateau = 0; ligne_plateau < 7; ligne_plateau++) {
        print_ligne_plateau(plateau, ligne_plateau, jetons, joueurs, nb_joueurs);
    }
    print_pied_plateau();
    printf("\n");
    // Affichage de la tuile libre
    print_bloc(tuile_libre, jetons);
    print_decks_joueurs(plateau, jetons, n, tab, nb_joueurs);
}

struct bloc insere_tuile(struct bloc p[7][7], struct bloc tuile) {
    struct bloc retour_tuile;
    int direction;
    int ligne = 0;
    int colonne = 0;

    printf("\nInsertion Tuile : Indiquez la direction (4 <- | ^ 8 | v 2 | -> 6)  : ");
    scanf("%d", &direction);
    switch (direction)
    {
        case 4:
            printf("\nIndiquez la ligne d'insertion : ");
            scanf("%d", &ligne);
            retour_tuile = p[ligne - 1][0];
            for (int i = 0; i < 6; i++) {
                p[ligne - 1][i] = p[ligne - 1][i + 1];
            }
            p[ligne - 1][6] = tuile;
            break;
        case 6:
            printf("\nIndiquez la ligne d'insertion : ");
            scanf("%d", &ligne);
            retour_tuile = p[ligne - 1][6];
            for (int i = 6; i > 0; i--) {
                p[ligne - 1][i] = p[ligne - 1][i - 1];
            }
            p[ligne - 1][0] = tuile;
            break;
        case 2:
            printf("\nIndiquez la colonne d'insertion : ");
            scanf("%d", &colonne);
            retour_tuile = p[6][colonne - 1];
            for (int i = 6; i > 0; i--) {
                p[i][colonne - 1] = p[i - 1][colonne - 1];
            }
            p[0][colonne - 1] = tuile;
            break;
        case 8:
            printf("\nIndiquez la colonne d'insertion : ");
            scanf("%d", &colonne);
            retour_tuile = p[0][colonne - 1];
            for (int i = 0; i < 6; i++) {
                p[i][colonne - 1] = p[i + 1][colonne - 1];
            }
            p[6][colonne - 1] = tuile;
            break;
    }
    return retour_tuile;
}

void save(char sauv, struct bloc** plateau, struct joueur* joueurs, struct piece* jetons, struct bloc tuile_libre){

    int joueur_ligne = joueurs[0].ligne;
    int joueur_colonne = joueurs[0].colonne;
    int joueur_ligne1 = joueurs[1].ligne;
    int joueur_colonne1 = joueurs[1].colonne;
    int joueur_ligne2 = joueurs[2].ligne;
    int joueur_colonne2 = joueurs[2].colonne;
    int joueur_ligne3 = joueurs[3].ligne;
    int joueur_colonne3 = joueurs[3].colonne;


    FILE* pf = NULL;
    pf = fopen( sauv+".txt","w");

    fprintf(pf,"%d",joueur_ligne);
    fprintf(pf,"%d",joueur_colonne);

    fclose(pf);
    pf = NULL;
    printf("Votre partie a bien été sauvegardé !");

}

void charger(char name){

    FILE* pf = NULL;
    pf = fopen( name+".txt","a+");
    if (pf == NULL){
        printf("Ce fichier n'existe pas");

    }
    else {

        fscanf(pf, "%d", &ligne1);
        fscanf(pf, "%d", &col1);
        fscanf(pf, "%d", &ligne2);
        fscanf(pf, "%d", &col2);
        fscanf(pf, "%d", &ligne3);
        fscanf(pf, "%d", &col3);
        fscanf(pf, "%d", &ligne4);
        fscanf(pf, "%d", &col4);

    }

}
void menujeu(){
    int choix;
    struct bloc** plateau;struct joueur* joueurs; struct piece* jetons; struct bloc tuile_libre;
    printf("0: continuer la partie\n"
           "1: Sauvegarder la partie\n"
           "2: Quitter le jeu\n");

    scanf("%d",&choix);
    switch(choix){
        case 0:
        {
            charger("sauvtp");
            break;
        }

        case 1:{
            char nom;
            printf("Sous quel nom voulez vous sauvegarder la partie ?");
            scanf("%s", &nom);
            save(nom, plateau, joueurs,jetons,tuile_libre);
        }



        case 2:
            printf("Vous avez quitté le jeu");
            break;

    }
}

void sauvtemp(struct bloc** plateau, struct joueur* joueurs, struct piece* jetons, struct bloc tuile_libre){ //sauvegarde temporaire

    FILE* pf = NULL;
    pf = fopen( "sauvtp.txt","w");

    int joueur_ligne = joueurs[0].ligne;
    int joueur_colonne = joueurs[0].colonne;
    int joueur_ligne1 = joueurs[1].ligne;
    int joueur_colonne1 = joueurs[1].colonne;
    int joueur_ligne2 = joueurs[2].ligne;
    int joueur_colonne2 = joueurs[2].colonne;
    int joueur_ligne3 = joueurs[3].ligne;
    int joueur_colonne3 = joueurs[3].colonne;
    fprintf(pf,"%d",joueur_ligne);
    fprintf(pf,"%d",joueur_colonne);
    fprintf(pf,"%d",joueur_ligne1);
    fprintf(pf,"%d",joueur_colonne1);
    fprintf(pf,"%d",joueur_ligne2);
    fprintf(pf,"%d",joueur_colonne2);
    fprintf(pf,"%d",joueur_ligne3);
    fprintf(pf,"%d",joueur_colonne3);

    fclose(pf);
    pf = NULL;

}

void labyrinthe(int nb_joueur, int N) {
    srand(time(NULL)); // intialisation de la souche aléatoirement

    Color(15,0);
    // initialisations des variables globales
    int Case;
    struct bloc plateau[7][7];
    struct piece jetons[32];
    struct bloc tuile_restante;
    struct joueur joueurs[4];
    int direction = 0;
    int emplacement = 0;
    int num_tresor=0;
    struct tresors tab_tresors[NUM_STRINGS]= {{'A',0,0},{'B',0,0}, {'C',0,0},{'D',0,0},{'E',0,0},{'F',0,0},{'G',0,0},{'H',0,0},{'I',0,0},
                                              {'J',0,0},{'K',0,0},{'L',0,0},{'M',0,0},{'N',0,0},{'O',0,0},
                                              {'P',0,0},{'Q',0,0},{'R',0,0},{'S',0,0},{'T',0,0},{'U',0,0},{'V',0,0},{'W',0,0},{'X',0,0}};

    // Initialisation du plateau de jeu
    tuile_restante = init_plateau(plateau, jetons, joueurs, tuile_restante);

    // initialisation des trésors
    init_jetons(jetons, joueurs);
    // initialisation du deck des joueurs
    init_deck_joueurs(tab_tresors, nb_joueur);
    // placement des tuiles sur le plateau
    struct bloc tuile_libre = placement_tuiles_debut_partie(plateau);
    // placement des trésors sur le plateau
    init_tresor(plateau);
    // Affichage du plateau
    print_plateau(plateau, joueurs, jetons, tuile_libre, N, tab_tresors, nb_joueur);

    printf("\n");

    int nbre_tour = 1;

    int ch;
    for (nbre_tour = 1; nbre_tour < 30; nbre_tour++)
    {
        printf("///////////tour %d///////////\n", nbre_tour);
        int numero_joueur = 0;
        int joueur_partie = nb_joueur;
        printf("Voulez-vous continuer la partie ? 1: Oui 2: Non");
        scanf("%d",&ch);
        if (ch == 2){
            menujeu();
        }
        else
        {
            while (numero_joueur >= 0 && numero_joueur < joueur_partie)
            {
                int nbre_rotation = 0;
                Color( jetons[numero_joueur+3].couleur_texte, jetons[numero_joueur+3].couleur_fond);
                printf("\nJoueur %c ", jetons[numero_joueur+3].charactere);
                Color(15,0);
                printf("\npressez 1 si vous voulez effectuer une rotation de la tuile restante, sinon autre nombre:");
                scanf("%d", &nbre_rotation);
                while (nbre_rotation == 1)
                {
                    tuile_libre = orientation_tuile(tuile_libre, nbre_rotation);
                    print_plateau(plateau, joueurs, jetons, tuile_libre, N, tab_tresors, nb_joueur);
                    Color( jetons[numero_joueur+3].couleur_texte, jetons[numero_joueur+3].couleur_fond);
                    printf("\njoueur %c", jetons[numero_joueur+3].charactere);
                    Color(15,0);
                    printf("\nVoulez encore effectuer une rotation? (1 pour oui autre pour non) =>");
                    scanf("%d", &nbre_rotation);
                }
                print_plateau(plateau, joueurs, jetons, tuile_libre, N, tab_tresors, nb_joueur);

                Color( jetons[numero_joueur+3].couleur_texte, jetons[numero_joueur+3].couleur_fond);
                printf("\nJOUEUR %c", jetons[numero_joueur+3].charactere);
                Color(15,0);

                tuile_libre = insere_tuile(plateau, tuile_libre);
                printf("   ");
                print_plateau(plateau, joueurs, jetons, tuile_libre, N, tab_tresors, nb_joueur);
                Color( jetons[numero_joueur+3].couleur_texte, jetons[numero_joueur+3].couleur_fond);
                printf("\nJOUEUR %c", jetons[numero_joueur+3].charactere);
                Color(15,0);
                printf("\nDeplacement ( > 6 / 2 v / 4 < / 8 ^ et 9  fin de tour) => ");
                scanf("%d", &direction);

                while (direction != 9) //deplacement des joueurs
                {
                    Case = move_joueur(plateau,joueurs,numero_joueur,direction);
                    if(Case!=1)
                    {
                        if(Case>7)
                        {
                            num_tresor = get_first_carte_tresor(numero_joueur, tab_tresors);
                            if((tab_tresors[num_tresor].nom-65+7)==Case)
                            {
                                tab_tresors[num_tresor].statut = 1;
                                jetons[Case].situation = numero_joueur+3;
                            }
                        }
                        /*situation = id du joueur
                        get tresor pour savoir quel trésor
                        maj de la situation avec l'id du joueur*/

                        //jetons[plateau[joueurs[numero_joueur].ligne/3][joueurs[numero_joueur].colonne / 3].B[1]].situation = numero_joueur + 3;
                        printf("\n   ");
                        print_plateau(plateau, joueurs, jetons, tuile_libre, N, tab_tresors, nb_joueur);
                        printf("\n");
                    }
                    else if ((direction > 0) && (move_joueur(plateau, joueurs, numero_joueur, direction) == 0))
                    {
                        printf("\n");
                        print_plateau(plateau, joueurs, jetons, tuile_libre, N, tab_tresors, nb_joueur);
                        printf("\n");
                    }
                    else
                    {
                        printf("Déplacement interdit\n");
                    }
                    Color( jetons[numero_joueur+3].couleur_texte, jetons[numero_joueur+3].couleur_fond);
                    printf("\nJOUEUR %c", jetons[numero_joueur+3].charactere);
                    Color(15,0);
                    printf("\nDeplacement ( > 6 / 2 v / 4 < / 8 ^ et 9  fin de tour) => ");
                    scanf("%d", &direction);
                }
                printf("\n");
                if (tab_tresors==3) // tous les tresors ont été récupérés
                {

                }

                numero_joueur++;

            }
            sauvtemp(plateau,joueurs,jetons,tuile_libre);
        }}
///////////////////////////////////////////
}



int affmenu() {
    int choix;
    do {printf("MENU\n");
        printf("1: Nouvelle Partie\n");
        printf("2: Charger une partie\n");
        printf("3: Afficher les regles/ credits\n");
        printf("4: Mode Triche\n");
        printf("5: Quitter\n");
        scanf("%d", &choix);
    }while(choix<1 || choix>6);

    return choix;
}


int nbjoueur() {
    int nbjou;
    printf("\n");
    printf("2: 2 joueurs\n"
           "3: 3 joueurs\n"
           "4: 4 joueurs =>");
    scanf("%d", &nbjou);
    return nbjou;
}

int confirmation() {
    int c;
    printf("Confirmez-vous ? \n"
           "1: Oui ou 2: NON =>");
    scanf("%d", &c);
}


void regle_jeu(){
    printf("\n");
    printf("LES REGLES DU JEU: ");
    printf("\n");

    printf("Le Labyrinthe peut se jouer a partir de 7 ans, de 2 a 4 joueurs. \n");
    printf("\n");

    printf ("LES COMPOSANTS:\n");
    printf("- 1 plateau de jeu avec 16 plaques couloirs fixes "
           "- 34 plaques couloirs à placer "
           "- 24 cartes tresors "
           "- 4 pions distincts ");
    printf("\n");
    printf("Cartes Tresors: \n"
           "le lapin blanc = A\n"
           "l'horloge = B\n"
           "La serrure = C\n"
           "La chenille = D\n"
           "le chat = E \n"
           "la theiere = F \n"
           "les tasses de the = G\n"
           "le chapeau = H\n"
           "les roses = I \n"
           "le noeud papillon = J \n"
           "la clef = K \n"
           "la potion magique =  L \n"
           "jeu de carte noire = M \n"
           "jeu de carte rouge = N \n"
           "reine de coeur = O\n"
           "couronne= P\n"
           "champignon = Q \n"
           "livre = R \n"
           "spectre royale = \n"
           "monocle = T\n"
           "miroir = U \n"
           "escalier en colimacon = \n"
           "parapluie = X \n"
           "feuille verte = Y\n");

    printf("LE BUT DU JEU: \n");
    printf(" Vous penetrez dans le labyrinthe enchantee du monde d'Alice au pays des merveilles "
           "a la recherche de trésors et de mythiques creatures  "
           "Chacun d'entre vous essaye de creer des chemins astucieux pour atteindre les tresors que vous convoitez. "
           "Le gagnant de la partie sera celui ayant recuperer tous ses tresors et rejoint sa case depart en premier !! \n");
    printf("\n");

    printf("DEROULEMENT DE LA PARTIE: \n");
    printf("Le dernier joueur a avoir participe à une chasse aux tresors entame la partie. Le jeu se poursuit dans le sens des aiguilles d’une montre.\n");
    printf(" Le tour d'un joueur se decompose en deux parties: 1. modifier les couloirs \n"
           "                                                   2. Deplacer son pion\n ");
    printf("Quand vient son tour, le joueur doit essayer d atteindre la case sur laquelle se trouve le premier tresor de sa liste.\n"
           " Pour cela, il modifie toujours D ABORD le labyrinthe en insérant la plaque Couloir, PUIS deplace son pion.\n");

    printf("\n");
    printf("1. Modification des couloirs: \n");
    printf("Tout autour du plateau figurent 12 fleches. Elles indiquent les endroits ou peut etre inseree la plaque supplementaire.\n");
    printf("CONTRAINTE: une plaque ne peut jamais etre reintroduite a l'endroit meme d ou elle vient d etre expulsee par le joueur precedent.\n");
    printf("\n");
    printf("Si, en faisant coulisser les couloirs, un joueur expulse son pion ou un pion adverse du plateau,\n"
           "celui-ci est alors place à l’oppose, sur la plaque qui vient d’etre introduite\n");
    printf("\n");
    printf("2. Deplacement du pion: \n");
    printf("Apres avoir modifie le labyrinthe, le joueur peut deplacer son pion jusqu’a n’importe quelle case en suivant un couloir ininterrompu.\n"
           "Il peut se deplacer aussi loin qu’il veut. Il est aussi permis de rester sur place.\n"
           "Si un joueur atteint le tresor recherche, il l a trouve ! Il peut ainsi se concentrer sur son prochain objectif: le tresor suivant de sa liste !\n");
    printf("\n");
    printf("LA FIN DE LA PARTIE:\n");
    printf("Le vainqueur est le premier joueur a avoir trouve tous ses tresors et a avoir ramener son pion a son point de depart.\n");


    printf("\n");

    printf(" QUE LE MEILLEUR GAGNE !\n");
}

int menu() {
    int n;
    int N;

    switch (affmenu()) {

        case 1:{
            do {
                printf("Une nouvelle partie a ete: cree. \n "
                       "Combien y'a t-il de joueurs?");
                switch (nbjoueur()) {
                    case 2:
                        n = 2;

                        printf("il y a 2 joueurs.");
                        switch (confirmation()) {
                            case 1:
                                printf("Jouez à 2.\n");
                                printf("12 cartes vont etre distribuees a chacun des joueurs !\n");
                                N = 12;
                                labyrinthe(n, N);

                                break;

                            case 2:
                                printf("Retour\n");
                                printf("\n");
                                menu();
                                break;

                        }

                    case 3:
                        printf("il y a 3 joueurs.");
                        n = 3;
                        switch (confirmation()) {
                            case 1:
                                printf("Jouez à 3.");
                                printf("8 cartes vont etre distribuees a chacun des joueurs !\n");
                                N = 8;
                                labyrinthe(n, N);
                                break;

                            case 2:
                                printf("Retour");
                                printf("\n");
                                menu();
                                break;

                        }

                    case 4:
                        printf("il y a 4 joueurs.");
                        n = 4;


                        switch (confirmation()) {
                            case 1:
                                printf("Jouez à 4.");
                                printf("6 cartes vont etre distribuees a chacun des joueurs !\n");
                                N = 6;
                                labyrinthe(n, N);

                                break;

                            case 2:
                                printf("Retour");
                                printf("\n");
                                menu();
                                break;
                        }
                }


            } while (nbjoueur() < 2 || nbjoueur() > 4);

            break;
        }


        case 2: {
            printf("Vous souhaitez charger une partie. \n"
                   "Quel est le nom sous lequel vous l'avez enregistré ?:\n");

            char sauv;
            scanf("%c", &sauv);
            charger(sauv);
            menu();


            break;
        }

        case 3: {
            regle_jeu();
            printf("\n");
            menu();
            break;
        }

        case 4:{
            printf("Bien tente mais malheureusement pour vous, il va falloir gagner la partie sans tricher\n ");
            printf("\n");
            menu();
            break;
        }

        case 5: {
            printf("Vous souhaitez quitter le jeu.");

            break;
        }
    }

    return 0;
}


int main(){

    printf(":::            :::     :::::::::  :::   ::: :::::::::  ::::::::::: ::::    ::: ::::::::::: :::    ::: :::::::::: \n"
           ":+:          :+: :+:   :+:    :+: :+:   :+: :+:    :+:     :+:     :+:+:   :+:     :+:     :+:    :+: :+:\n"
           "+:+         +:+   +:+  +:+    +:+  +:+ +:+  +:+    +:+     +:+     :+:+:+  +:+     +:+     +:+    +:+ +:+\n"
           "+#+        +#++:++#++: +#++:++#+    +#++:   +#++:++#:      +#+     +#+ +:+ +#+     +#+     +#++:++#++ +#++:++#\n"
           "+#+        +#+     +#+ +#+    +#+    +#+    +#+    +#+     +#+     +#+  +#+#+#     +#+     +#+    +#+ +#+\n"
           "#+#        #+#     #+# #+#    #+#    #+#    #+#    #+#     #+#     #+#   #+#+#     #+#     #+#    #+# #+#\n"
           "########## ###     ### #########     ###    ###    ### ########### ###    ####     ###     ###    ### ##########\n\n");


    printf("++++++ +       +  ++++++  ++++++      ++++++  +    +      ++++++ +++++ +   + ++++++    ++++++ ++++++ ++++++\n"
           "+    + +       +  +       +           +    +  +    +      +    + +   + +   + +         +    + +      +     \n"
           "++++++ +       +  +       ++++        ++++++  +    +      ++++++ +++++ +++++ ++++++    +    + ++++   ++++++\n"
           "+    + +       +  +       +           +    +  +    +      +      +   +   +        +    +    + +           +\n"
           "+    + ++++++  +  ++++++  ++++++      +    +  ++++++      +      +   +   +   ++++++    ++++++ ++++++ ++++++\n");

    printf ("\n");

    printf("               ++   ++  ++++++  ++++++ ++        ++ ++++++ + +       +      ++++++ ++++++\n"
           "               + + + +  +       +    +  ++      ++  +      + +       +      +      +     \n"
           "               +  +  +  ++++    ++++++   ++    ++   ++++   + +       +      ++++   ++++++\n"
           "               +     +  +       +    +     ++ ++    +      + +       +      +           +\n"
           "               +     +  ++++++  +    +       +      ++++++ + ++++++  ++++++ ++++++ ++++++\n");

    printf("\n");
    menu();
}