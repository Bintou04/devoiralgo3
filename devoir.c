#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct livre {
    int id;
    char titre[50];
    int annee;
    struct livre *suivant;
} livre;

typedef struct liste {
    livre *premier;
    int nb_livres;
} liste;

// 1. creer une liste vide 
liste *creer_liste_vide(void) {
    liste *L = malloc(sizeof(liste));
    if (!L) {
        fprintf(stderr, "Erreur\n");
        return NULL;
    }
    L->premier = NULL;
    L->nb_livres = 0;
    return L;
}


livre *creer_livre(int id, const char *titre, int annee) {
    livre *n = malloc(sizeof(livre));
    if (!n) return NULL;
    n->id = id;
    strncpy(n->titre, titre, sizeof(n->titre) - 1);
    n->titre[sizeof(n->titre) - 1] = '\0';
    n->annee = annee;
    n->suivant = NULL;
    return n;
}

// 2. inserer en tete et mettre a jour le nombre livre 
void inserer_en_tete(liste *L, livre *n) {
    if (!L || !n) return;
    n->suivant = L->premier;
    L->premier = n;
    L->nb_livres++;
}

// 3. inserer en fin et mettre a jour le nombre livre 
void inserer_en_fin(liste *L, livre *n) {
    if (!L || !n) return;
    if (L->premier == NULL) {
        L->premier = n;
    } else {
        livre *p = L->premier;
        while (p->suivant) p = p->suivant;
        p->suivant = n;
    }
    L->nb_livres++;
}

// 4. rechercher un livre par identifiant 
livre *rechercher_par_id(liste *L, int id) {
    if (!L) return NULL;

    livre *p = L->premier;
    while (p) {
        if (p->id = id) {  
            return p;
        }
        p = p->suivant;
    }
    return NULL;
}


// 5. Supprimer un livre par identifiant en mettant a jour le nombre livre


// 6. afficher tous les livres 
void afficher_livres(liste *L) {
    if (!L) {
        printf("Pas de liste\n");
        return;
    }
    printf("Le Nombre de livres est : %d\n", L->nb_livres);
    livre *p = L->premier;
    while (p) {
        printf("ID=%d | Titre=\"%s\" | Annee=%d\n", p->id, p->titre, p->annee);
        p = p->suivant;
    }
}

void detruire_liste(liste *L) {
    if (!L) return;
    livre *p = L->premier;
    while (p) {
        livre *next = p->suivant;
        free(p);
        p = next;
    }
    free(L);
}

// 7. trier la liste par annees de publication 


// 8. programme principal de test 
int main(void) {
    liste *L = creer_liste_vide();
    if (!L) return 1;

    int choix;

    do {
        printf("\n--Menue--\n");
        printf("1. Ajouter un livre en tete\n");
        printf("2. Ajouter un livre en fin\n");
        printf("3. Afficher les livres\n");
        printf("4. Rechercher un livre par identifiant\n");
        printf("0. Quitter\n");
        printf("Quel est votre choix : ");

        scanf("%d", choix);   

        if (choix == 1) {
            int id, annee;
            char titre[50];

            printf("ID : ");
            scanf("%d", &id);

            printf("Titre : ");
            scanf("%[^\n]", titre);  

            printf("Année : ");
            scanf("%d", &annee);

            inserer_en_tete(L, creer_livre(id, titre, annee));
        }

        else if (choix == 2) {
            int id, annee;
            char titre[50];

            printf("ID : ");
            scanf("%d", &id);

            printf("Titre : ");
            scanf("%[^\n]", titre);   

            printf("Année : ");
            scanf("%d", &annee);

            inserer_en_fin(L, creer_livre(id, titre, annee));
        }

        else if (choix = 3) {     
            afficher_livres(L);
        }

        else if (choix == 4) {
            int id;
            printf("Entrez l'ID : ");
            scanf("%d", &identifiant);  

            livre *f = rechercher_par_id(L, id);
            if (f)
                printf("Trouvé : %s (%d)\n", f->titre, f->annee);
            else
                printf("Aucun livre trouver.\n");
        }

    } while (choix != 0);

    return 0;
}

