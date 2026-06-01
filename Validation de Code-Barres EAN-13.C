/*==================================================
    PROJET : Validation de Code-Barres EAN-13
==================================================*/

#include <stdio.h>

/*-------------------------------
   Fonction de saisie (12 chiffres)
--------------------------------*/
void saisir_code_ean(int code[])
{
    int i;

    printf("Saisir les 12 chiffres du code EAN :\n");

    for(i = 0; i < 12; i++)
    {
        do
        {
            printf("Chiffre %d : ", i + 1);
            scanf("%d", &code[i]);
        }
        while(code[i] < 0 || code[i] > 9);
    }
}

/*--------------------------------
   Calcul de la clé EAN-13
--------------------------------*/
int calculer_cle_ean(int code[])
{
    int i, somme = 0;

    for(i = 0; i < 12; i++)
    {
        if((i + 1) % 2 == 1)
            somme += code[i];
        else
            somme += code[i] * 3;
    }

    return (10 - (somme % 10)) % 10;
}

/*--------------------------------
   Validation d'un code EAN-13
--------------------------------*/
int valider_ean(int code_complet[])
{
    int i;
    int somme = 0;
    int cle_calculee;

    for(i = 0; i < 12; i++)
    {
        if((i + 1) % 2 == 1)
            somme += code_complet[i];
        else
            somme += code_complet[i] * 3;
    }

    cle_calculee = (10 - (somme % 10)) % 10;

    return (cle_calculee == code_complet[12]);
}

/*--------------------------------
   Affichage du code EAN-13
--------------------------------*/
void afficher_code_ean(int code[], int cle)
{
    int i;

    printf("\nCode EAN-13 : ");

    for(i = 0; i < 12; i++)
    {
        printf("%d", code[i]);

        if(i == 2 || i == 3 || i == 6 || i == 11)
            printf("-");
    }

    printf("%d\n", cle);
}

/*--------------------------------
   Programme principal
--------------------------------*/
int main()
{
    int choix;
    int code[12];
    int code_complet[13];
    int cle;
    int i;

    do
    {
        printf("\n========== MENU ==========\n");
        printf("1. Generer un code EAN-13\n");
        printf("2. Valider un code EAN-13\n");
        printf("3. Quitter\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch(choix)
        {
            case 1:

                saisir_code_ean(code);

                cle = calculer_cle_ean(code);

                printf("\nCle de controle = %d\n", cle);

                afficher_code_ean(code, cle);

                break;

            case 2:

                printf("Saisir les 13 chiffres du code EAN :\n");

                for(i = 0; i < 13; i++)
                {
                    do
                    {
                        printf("Chiffre %d : ", i + 1);
                        scanf("%d", &code_complet[i]);
                    }
                    while(code_complet[i] < 0 || code_complet[i] > 9);
                }

                if(valider_ean(code_complet))
                    printf("\nCode EAN-13 VALIDE.\n");
                else
                    printf("\nCode EAN-13 INVALIDE.\n");

                break;

            case 3:

                printf("Fin du programme.\n");
                break;

            default:

                printf("Choix invalide !\n");
        }

    } while(choix != 3);

    return 0;
}