#include<windows.h>
#include<locale.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

typedef struct {
    int j, m, a;
} DateNaiss;

typedef struct {
    char mat[50], genre[10];
    char prenom[200], nom[100], adresse[100];
    char num[50];
    int age;
    DateNaiss dn;
} Patient;

///DEBUT DES PROTOTYPES

int gestion_des_acces();
void menu();
Patient saisiePatient();
void affichagePatient(Patient p);
void creationDossierPatient(Patient tab[], int N);
void consulterDossierPatient(Patient tab[], int N);
void trierDossierPatient(Patient tab[], int N);
void affichageDeTousLesPatients();
void suppressionDossierPatient();
void recherchePatient();
void saisirPlusieursPatients(int N);
int compterPatients();

///FIN DES PROTOTYPES

int gestion_des_acces()
{
    char utilisateur[100], mot_de_passe[100];
    printf("=========== INFORMATION DE CONNEXION ========== \n");
    printf("Entrez le nom d'utilisateur : ");
    fgets(utilisateur, sizeof(utilisateur), stdin);
    utilisateur[strcspn(utilisateur, "\n")] = '\0';
    printf("Entrez le mot de passe : ");
    fgets(mot_de_passe, sizeof(mot_de_passe), stdin);
    mot_de_passe[strcspn(mot_de_passe, "\n")] = '\0';

    if (strcmp(utilisateur, "admin229@gmail.com") == 0 && strcmp(mot_de_passe, "admin229") == 0 ) {

        return 1;
    }
    else if (strcmp(utilisateur, "medecin229@gmail.com") == 0 && strcmp(mot_de_passe, "medecin229") == 0) {
        return 2 ;
    }
    else if (strcmp(utilisateur, "personnel229@gmail.com") == 0 && strcmp(mot_de_passe, "personnel229") == 0) {
        return 3;
    }
    else {
        return 0;
    }
}


void menu()
{
    int test, choix, N;
    Patient tabP[100];
    Patient p;
    int A,nb;

    A = gestion_des_acces();
    if (A==0)
    {
        puts("======= Aucun accès autorisé ======= \n");
        return ;
    }
    if (A==1)
    {
        puts(" \n ==========Authentification réussie!! ========== ");
        puts(" ======= Connecté en tant que administrateur ======== \n");
    }
    if (A==2)
    {
        puts("==========Authentification réussie!! ============ ");
        puts(" ======= Connecté en tant que medecin ======= \n");
    }
    if (A==3)
    {
        puts("==========Authentification réussie!! ============");
        puts(" ======== Connecté en tant que personnel ======== \n");
    }

        puts(" ======================= GESTION DES DOSSIERS =========================== \n");

    do
    {
        puts("   +++++++++++++++++++++++ MENU ++++++++++++++++++++++++++  \n");
        puts("1 - Creation du Dossier des Patients. ");
        puts("2 - Affichage du Dossier des Patients. ");
        puts("3 - Ajout au Dossier des Patients. ");
        puts("4 - Suppression du Dossier des Patients.");
        puts("5 - Rapports et Statistiques du Dossier des Patients.");
        puts("6 - Recherche de patient.");
        puts("7 - Exit");
        do {
            printf("Veuillez saisir une option: ");
            test = scanf("%d", &choix);
            while (getchar() != '\n');
        } while (test==0 || choix>8 || choix<=0);
        switch (choix) {
            case 1:  if(A==1 || A==2 || A==3)
                    {
                        puts("\a ============== CREATION DU DOSSIER DES PATIENTS ==================== \n");
                        puts("Vous avez choisi d'enrégistrer un patient dans votre Dossier Patient. ");
                        p=saisiePatient();
                    }
                     else
                    {
                        puts("======= Aucun accès autorisé =======");
                    }
                break;

            case 2: if(A==1 || A==2 || A==3)
                    {
                        puts("\a =================== CONSULTATION DU DOSSIER DES PATIENTS ================== ");
                        puts("Vous avez choisi de consulter le contenu de votre Dossier Patient.");
                        affichageDeTousLesPatients();
                    }
                    else
                    {
                        puts("======= Aucun accès autorisé =======");
                    }
                break;
            case 3: if(A==1 || A==2)
                    {
                        puts("\a ========================= AJOUT AU DOSSIER PATIENT ====================");
                        puts("Vous avez choisi d'ajouter du contenu a votre Dossier Patient.");
                        do
                        {
                            printf("Combien de patients voulez vous enrégistrer?: ");
                            test=scanf("%d",&N);
                            fflush(stdin);
                        }while(test==0 || N<=0);
                            saisirPlusieursPatients(N);
                    }
                    else
                    {
                        puts("======= Aucun accès autorisé =======");
                    }
                break;
            case 4: if(A==1)
                    {
                        puts("\a =========================  SUPPRESSION DU DOSSIER DES PATIENTS ====================");
                        puts("Vous avez choisi de supprimer votre Dossier Patient.");
                        suppressionDossierPatient();
                    }
                    else
                    {
                        puts("======= Aucun accès autorisé =======");
                    }
                break;

            case 5: if(A==1 || A==2)
                    {
                        puts("\a ========================= RAPPORTS ET STATISTIQUES ====================");
                        puts("Vous avez choisi de faire les rapports et statistiques de votre Dossier Patient.");
                        nb=compterPatients();
                        printf("Vous avez actuellement %d patient(s) dans votre Dossier Patient. \n ",nb);
                    }
                    else
                    {
                        puts("======= Aucun accès autorisé =======");
                    }
                break;
            case 6: if(A==1 || A==2 || A==3)
                    {
                         puts("\a ========================= RECHERCHE DE PATIENTS ========================");
                        puts("Vous aviez choisi de rechercher un patient.");
                        recherchePatient() ;
                    }
                    else
                    {
                        puts("======= Aucun accès autorisé =======");
                    }
                break;
            case 7: puts("\a AU REVOIR ET MERCI DE VOTRE FIDELITE !!!!");
                break;
            default: puts("\a Veuillez saisir une option valide.");
                break;
        }
        system("pause");
        system("cls");
    } while (choix!=7);
}


Patient saisiePatient()
{
    Patient p;
    int test;

    FILE*fichierPatient=fopen("DossierPatient.txt","a");

    if (fichierPatient==NULL)
    {
        perror("Erreur d'ouverture du fichier ");
        puts("\a Veuillez réessayer !");
        exit(EXIT_FAILURE);
    }

    printf("Entrez le nom: ");
    fgets(p.nom, sizeof(p.nom), stdin);
    strtok(p.nom, "\n");
    strupr(p.nom);

    printf("Entrez le prénom: ");
    fgets(p.prenom, sizeof(p.prenom), stdin);
    strtok(p.prenom, "\n");

    do
    {
        printf("Genre (masculin/feminin): ");
        fgets(p.genre, sizeof(p.genre), stdin);
        strtok(p.genre, "\n");
        strlwr(p.genre);
    } while (strcmp(p.genre, "masculin") != 0 && strcmp(p.genre, "feminin") != 0);

    do {
        printf("Entrez l'âge: ");
        test = scanf("%d", &p.age);
        while (getchar() != '\n');
    } while (p.age <= 0 || test == 0);

    do
    {
        printf("Entrez la date de naissance (jj/mm/aaaa): ");
        test = scanf("%d/%d/%d", &p.dn.j, &p.dn.m, &p.dn.a);
        while (getchar() != '\n');
    } while (p.dn.j < 1 || p.dn.j > 31 || p.dn.m < 1 || p.dn.m > 12 || p.dn.a < 1600 || p.dn.a > 2024 || test != 3);

    printf("Entrez le numéro de téléphone: ");
    fgets(p.num, sizeof(p.num), stdin);
    strtok(p.num, "\n");

    printf("Entrez l'adresse: ");
    fgets(p.adresse, sizeof(p.adresse), stdin);
    strtok(p.adresse, "\n");

    sprintf(p.mat, "%c%c%02d%03d-PATIENT", p.nom[0], p.prenom[0], p.dn.j, p.age);

    fprintf(fichierPatient, "%s ; %s ; %s ; %d ans ; %02d/%02d/%04d ; %s ; %s ; %s\n", p.nom, p.prenom, p.genre, p.age, p.dn.j, p.dn.m, p.dn.a, p.num, p.adresse, p.mat);

    puts("Nouveau patient enregistré avec succès !!! ");
    fclose(fichierPatient);

    return p;
}


void affichagePatient(Patient p)
{
    puts("\n");
    printf("Matricule du patient: %s \n",p.mat);
    printf("Nom du patient: %s \n", p.nom);
    printf("Prénom du patient : %s \n", p.prenom);
    printf("Genre du patient : %s \n", p.genre);
    printf("Age du patient : %d \n", p.age);
    printf("Date de naissance: %02d/%02d/%04d \n", p.dn.j, p.dn.m, p.dn.a);
    printf("Numéro de telephone: %s \n", p.num);
    printf("Adresse du patient: %s \n", p.adresse);
}

void affichageDeTousLesPatients()
{
    Patient p;
    int test;

    FILE*fichierPatient=fopen("DossierPatient.txt","r");

    if (fichierPatient==NULL)
    {
        perror("Erreur d'ouverture du fichier: ");
        puts("Veuillez réessayer ");
        exit(EXIT_FAILURE);
    }

    while (1)
        {
        test = fscanf(fichierPatient, " %49[^;] ; %49[^;] ; %9[^;] ; %d ans ; %d/%d/%d ; %14[^;] ; %99[^;] ; %19s \n",
                      p.nom, p.prenom, p.genre, &p.age, &p.dn.j, &p.dn.m, &p.dn.a, p.num, p.adresse, p.mat);

        if (test==EOF)
        {
            break;
        }
        if (test!=10)
        {
            puts("Erreur de lecture du fichier.");
            puts("\a Veuillez réessayer !!! ");
            fclose(fichierPatient);
            exit(EXIT_FAILURE);
        }
        affichagePatient(p);
    }
    fclose(fichierPatient);
}


void suppressionDossierPatient()
{
    Patient p;
    char matricule[50];
    int found = 0;

    printf("Entrez le matricule du patient à supprimer: ");
    fgets(matricule, sizeof(matricule), stdin);
    strtok(matricule, "\n");

    FILE*fichierPatient=fopen("DossierPatient.txt","r");
    FILE*tempFichier=NULL;
    tempFichier=fopen("temp.txt","w");

    if (fichierPatient==NULL || tempFichier==NULL)
    {
        perror("Erreur d'ouverture du fichier");
        puts("Veuillez réessayer ");
        exit(EXIT_FAILURE);
    }

    while (fscanf(fichierPatient, " %s ; %s ; %s ; %d ans ; %d/%d/%d ; %s ; %s ; %s \n",&p.nom, &p.prenom, &p.genre, &p.age, &p.dn.j, &p.dn.m, &p.dn.a, &p.num, &p.adresse, &p.mat)==10)
    {
        if (strcmp(p.mat, matricule)!=0)
        {
            fprintf(tempFichier, "%s ; %s ; %s ; %d ans ; %02d/%02d/%04d ; %s ; %s ; %s \n",p.nom, p.prenom, p.genre, p.age, p.dn.j, p.dn.m, p.dn.a, p.num, p.adresse, p.mat);
        }
        else
        {
            found = 1;
        }
    }

    fclose(fichierPatient);
    fclose(tempFichier);

    if (found!=1)
    {
        remove("DossierPatient.txt");
        rename("temp.txt", "DossierPatient.txt");
        printf("Le fichier Dossier Patient a été supprimé avec succès.\n");
    }
    else
    {
        remove("temp.txt");
        printf("Erreur lors de la suppression du fichier Dossier Patient. \n");
        printf("Le Dossier Patient n'a pas pu été supprimé.\n");
        printf("Veuillez réessayer!!!");
    }
}


void recherchePatient()
{
    Patient p;
    char matricule[50];
    char ligne[256];
    int found = 0;

    printf("Entrez le matricule du patient à rechercher: ");
    fgets(matricule, sizeof(matricule), stdin);
    strtok(matricule, "\n");

    FILE *fichierPatient=fopen("DossierPatient.txt","r");

    if (fichierPatient==NULL)
    {
        perror("Erreur d'ouverture du fichier");
        exit(EXIT_FAILURE);
    }

    while (fgets(ligne, sizeof(ligne), fichierPatient)!=NULL)
    {
        if (sscanf(ligne, " %49[^;] ; %99[^;] ; %9[^;] ; %d ans ; %d/%d/%d ; %19[^;] ; %99[^;] ; %49s",&p.nom, &p.prenom, &p.genre, &p.age, &p.dn.j, &p.dn.m, &p.dn.a, &p.num, &p.adresse, &p.mat) == 10)
        {
            if (strcmp(p.mat,matricule)==0)
            {
                found = 1;
                affichagePatient(p);
                break;
            }
        }
    }

    if (!found)
    {
        printf("Le patient avec le matricule %s n'a pas été trouvé.\n", matricule);
    }

    fclose(fichierPatient);
}



void saisirPlusieursPatients(int N)
{
    for (int i = 0; i < N; i++) {
        printf("\n===============Saisie N* %d ================== \n\n", i + 1);
        saisiePatient();
    }
}

int compterPatients()
{
    Patient p;
    int count = 0;
    char ligne[256];

    FILE*fichierPatient=fopen("DossierPatient.txt","r");

    if (fichierPatient==NULL)
    {
        perror("Erreur d'ouverture du fichier: ");
        printf("Assurez-vous que votre Dossier Patient existe et veuillez réessayer!!!\n");
        return 0;
    }
     while (fgets(ligne, sizeof(ligne), fichierPatient)!=NULL)
    {
        if (sscanf(ligne, " %49[^;] ; %99[^;] ; %9[^;] ; %d ans ; %d/%d/%d ; %19[^;] ; %99[^;] ; %49s",p.nom, p.prenom, p.genre, &p.age, &p.dn.j, &p.dn.m, &p.dn.a, p.num, p.adresse, p.mat) == 10)
        {
            count++;
        }
    }
    fclose(fichierPatient);
    return count;
}




