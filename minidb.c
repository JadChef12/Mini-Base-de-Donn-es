#include <stdio.h>
#include <string.h>
#include <ctype.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define FICHIER "etudiants.txt"
#define TEMP    "temp.txt"

/* Ignore le BOM UTF-8 (3 octets invisibles) que le Bloc-notes peut ajouter
   au debut du fichier, sinon la 1ere ligne n'est pas reconnue */
static const char *sans_bom(const char *ligne) {
    const unsigned char *u = (const unsigned char *)ligne;
    if (u[0] == 0xEF && u[1] == 0xBB && u[2] == 0xBF) return ligne + 3;
    return ligne;
}

/* Verifie si un ID existe deja */
int id_existe(int id) {
    FILE *file = fopen(FICHIER, "r");
    char ligne[256], nomLigne[100];
    int idLigne, trouve = 0;
    float noteLigne;

    if (file == NULL) return 0;

    while (fgets(ligne, sizeof(ligne), file)) {
        if (sscanf(sans_bom(ligne), "%d | %99s | %f", &idLigne, nomLigne, &noteLigne) == 3
            && idLigne == id) {
            trouve = 1;
            break;
        }
    }
    fclose(file);
    return trouve;
}

/* Si la ligne saisie depasse le buffer, on vide le reste pour ne pas
   l'interpreter comme une nouvelle commande (BUG 4) */
static void vider_reste(const char *ligne) {
    if (strchr(ligne, '\n') == NULL) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }
    }
}

int main() {
    char commande[256];
    char mot[20];
    int id;
    char nom[100];
    float note;
    char *p;

#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    printf("Mini-DB prete.\n");
    printf("  zid <id> <nom> <note>   : ajouter   (ex: zid 1 Sara 15.5)\n");
    printf("  wri                     : afficher tout\n");
    printf("  wri <nom>               : afficher un seul etudiant (ex: wri Sara)\n");
    printf("  mse7 <nom>              : supprimer un etudiant (ex: mse7 Sara)\n");
    printf("  mse7 kolchi             : supprimer TOUT\n");
    printf("  safit                   : quitter\n");

    while (1) {
        printf("db> ");

        if (fgets(commande, sizeof(commande), stdin) == NULL) break;
        vider_reste(commande);

        /* BUG 3 : accepte la virgule decimale (15,5 -> 15.5) */
        for (p = commande; *p; p++) if (*p == ',') *p = '.';

        if (sscanf(commande, "%19s", mot) != 1) continue;

        if (strcmp(mot, "safit") == 0 || strcmp(mot, "exit") == 0) {
            break;
        }

        else if (strcmp(mot, "zid") == 0) {
            if (sscanf(commande, "%*s %d %99s %f", &id, nom, &note) == 3) {

                /* BUG 2 : validation des valeurs */
                if (strcmp(nom, "kolchi") == 0) {
                    printf("Erreur : 'kolchi' Matqdch t5dmo.\n");}
                else if (strcmp(nom, "mse7") == 0) {
                    printf("Erreur : 'mse7' Matqdch t5dmo.\n");}
                else if (strcmp(nom, "zid") == 0) {
                    printf("Erreur : 'zid' Matqdch t5dmo.\n");}
                else if (strcmp(nom, "wri") == 0) {
                    printf("Erreur : 'wri' Matqdch t5dmo.\n");}
                else if (strcmp(nom, "safit") == 0) {
                    printf("Erreur : 'safit' Matqdch t5dmo.\n");
                } else if (id <= 0) {
                    printf("Erreur : l'ID 5so ykon positif.\n");
                } else if (note < 0 || note > 20) {
                    printf("Erreur : la note 5sa tkon mabin 0 et 20.\n");
                } else if (id_existe(id)) {
                    printf("Erreur : l'ID %d deja kayn. 3ti ID w7d a5or.\n", id);
                } else {
                    FILE *file = fopen(FICHIER, "a");
                    if (file != NULL) {
                        fprintf(file, "%d | %s | %.1f\n", id, nom, note);
                        fclose(file);
                        printf("Etudiant %s tzad !\n", nom);
                    } else {
                        printf("Erreur : maymknch ythal.\n");
                    }
                }
            } else {
                printf("haka 5dam : zid <id> <nom> <note>\n");
            }
        }

        else if (strcmp(mot, "wri") == 0 || strcmp(mot, "wrini") == 0) {
            FILE *file = fopen(FICHIER, "r");
            char ligne[256];

            if (file == NULL) {
                printf("makaynch.\n");
            }
            else if (sscanf(commande, "%*s %99s", nom) == 1) {
                char nomLigne[100];
                int idLigne, trouves = 0;
                float noteLigne;

                while (fgets(ligne, sizeof(ligne), file)) {
                    if (sscanf(sans_bom(ligne), "%d | %99s | %f", &idLigne, nomLigne, &noteLigne) == 3
                        && strcmp(nomLigne, nom) == 0) {
                        printf("%s", sans_bom(ligne));
                        trouves++;
                    }
                }
                fclose(file);
                if (trouves == 0) printf("had smya makaynach %s.\n", nom);
            }
            else {
                while (fgets(ligne, sizeof(ligne), file)) printf("%s", sans_bom(ligne));
                fclose(file);
            }
        }

        else if (strcmp(mot, "mse7") == 0) {

            if (sscanf(commande, "%*s %99s", nom) != 1) {
                printf("haka 5dam : mse7 <nom>   ou   mse7 kolchi\n");
            }
            else if (strcmp(nom, "kolchi") == 0) {
                char reponse[20];
                printf("tms7 kolchi ? Tapez ah pour confirmer : ");

                /* BUG 1 : l'ancien code comparait avec "" donc jamais vrai */
                if (fgets(reponse, sizeof(reponse), stdin) != NULL
                    && tolower((unsigned char)reponse[0]) == 'a'
                    && tolower((unsigned char)reponse[1]) == 'h') {
                    FILE *file = fopen(FICHIER, "w");
                    if (file != NULL) {
                        fclose(file);
                        printf("Tous les etudiants ont ete supprimes.\n");
                    } else {
                        printf("Erreur : impossible d'ouvrir le fichier.\n");
                    }
                } else {
                    printf("Annule. Rien n'a ete supprime.\n");
                }
            }
            else {
                FILE *in = fopen(FICHIER, "r");
                if (in == NULL) {
                    printf("Aucun etudiant enregistre.\n");
                } else {
                    FILE *out = fopen(TEMP, "w");
                    if (out == NULL) {
                        fclose(in);
                        printf("Erreur : impossible de creer %s.\n", TEMP);
                    } else {
                        char ligne[256], nomLigne[100];
                        int idLigne, supprimes = 0;
                        float noteLigne;

                        while (fgets(ligne, sizeof(ligne), in)) {
                            if (sscanf(sans_bom(ligne), "%d | %99s | %f", &idLigne, nomLigne, &noteLigne) == 3
                                && strcmp(nomLigne, nom) == 0) {
                                supprimes++;
                            } else {
                                fputs(ligne, out);
                            }
                        }
                        fclose(in);
                        fclose(out);

                        if (supprimes > 0) {
                            remove(FICHIER);
                            if (rename(TEMP, FICHIER) != 0)
                                printf("Erreur : rename a echoue.\n");
                            else
                                printf("%d etudiant(s) nomme(s) %s supprime(s).\n", supprimes, nom);
                        } else {
                            remove(TEMP);
                            printf("Aucun etudiant nomme %s.\n", nom);
                        }
                    }
                }
            }
        }

        else {
            printf("Commande non reconnue.\n");
        }
    }

    return 0;
}
