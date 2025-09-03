#include<stdio.h>     
#include<stdlib.h>                    /* Declarations des bibliothèques nécessaires pour ce projet */
#include<string.h>
#include <windows.h>


# define Max 10   // La taille maximale de la table de Hachage 


      
#define CYAN    "\033[36m"   /* Utilisation des codes ANSI d’échappement pour colorer des lignes spécifiques*/
#define RESET   "\033[0m"

 
                                  /* Declarations des structures */

typedef struct message{  // Noeud de la structure message 
	char str[100];
	struct message*suivant;
}message;

typedef struct FileMessage{ // Structure  File qui va stocker les messages 
	message *tete;
	message *queue;
}FileMessage;

typedef struct notifications{ // Noeud de la structure notification 
	char str[100];
	struct notifications *suivant;
}notifications;

typedef struct PileNotification{ // Structure Pile qui va stocker les notifications 
	notifications *top;
}PileNotification;

typedef struct Amis { //Structure LSC qui va gerer les amis d'un utilisateur 
	char nom[50];
	struct Amis*suivant;
}Amis;
 
typedef struct Commentaire {  // Structure Arbre N-aire qui gère les publications d'un utilisateur 
    char texte[100];                 // Le texte du commentaire
    char auteur[50];                 // Le nom de l’auteur du commentaire
    struct Commentaire* premierFils; // Premier sous-commentaire (réponse)
    struct Commentaire* suivant;     // Commentaire suivant (au même niveau)
} Commentaire;

 
typedef struct Historique{ // Structure LDC qui va gerer les historiques de connexion d'un utilisateur 
	char str[100];
	struct Historique *precedent;
	struct Historique *suivant;	
}Historique ;


typedef struct Utilisateur { // Structure Utilisateur qui sera stocké dans chaque case de la table de Hachage 
	char nom[50];
	FileMessage *filemessage;
	PileNotification *pilenotification;
	Amis *amis;
	Commentaire *commentaire;
	Historique *historique;
	struct Utilisateur *suivant ; 
}Utilisateur;

typedef struct TableHachage { // Declaration de la table de Hachage 
	Utilisateur **Table;
	int Taille;
}TableHachage;

                                          
                                           
int hachage (Utilisateur *U){  // Fonction de hachage 
	int somme=0;
	for(int i=0;i<strlen(U->nom);i++){
		somme+= (int)U->nom[i]; 
	}
		
	return somme % Max;
}                                           
                                /*Initialisation des structures */
                                
FileMessage *InitFileMessage(){ // Initialisation de la structure file 
	FileMessage * m= (FileMessage*)malloc(sizeof(FileMessage));
	if(m==NULL){
		printf("Memoire insuffisante!\n");
		return NULL; 
	}
	
	m->tete=m->queue=NULL;
	return m; 
}

PileNotification *InitPileNotification(){ // Initialisation de la structure pile 
	PileNotification *n =(PileNotification*)malloc(sizeof(PileNotification));
	if(n==NULL){
		printf("Memoire insuffisante!\n");
		return NULL;
	}
	
	n->top=NULL; 
	return n; 
}

Historique *InitHistorique (){
	Historique *h= (Historique *)malloc(sizeof(Historique));
	if(h==NULL){
		printf("Memoire insuffisante");
		return NULL; 
	}
	
	h->precedent=h->suivant=NULL;
	return h; 
}

Commentaire *InitCommentaire(){ // Initialisation de la structure Arbre N-aire 
	Commentaire *p= (Commentaire *)malloc(sizeof(Commentaire));
	if(p==NULL){
		printf("Memoire insuffisante!\n");
		return NULL;
	}
	
	p->premierFils=p->suivant=NULL; 
	return p; 
}

TableHachage * InitTableHachage(){ // Initialisation de la Table de Hachage 
	TableHachage *T =(TableHachage*)malloc(sizeof(TableHachage));
	if(T==NULL){
		printf("Memoire insuffisante !\n");
		exit(1);
	}
	
	T->Taille=Max;
	T->Table =(Utilisateur**)malloc(Max * sizeof(Utilisateur*));
	if(T->Table==NULL){
		printf("Memoire insuffisante !\n");
		free(T);
		exit(1);
	}
	
	for(int i=0;i<T->Taille;i++){
		T->Table[i]=NULL;
	}
	
	return T; 
}


                                             /* Implementations des fonctions */ 
                                             
void Notification (Utilisateur *U , char *texte){ // Fonction de notifications 
	notifications * n =(notifications*) malloc(sizeof(notifications));
	if(n==NULL){
		printf("Memoire insuffisante!\n");
		return;
	}
	
	strcpy(n->str,texte);
	n->suivant =U->pilenotification->top;
	U->pilenotification->top =n; 
}
                                             
Utilisateur* CreerUtilisateur() {  // Fonction de creation d'utilisateur 
    Utilisateur *U = (Utilisateur*) malloc(sizeof(Utilisateur));
    if (U == NULL) {
        printf("Memoire insuffisante !\n");
        return NULL;
    }

    printf("Entrez le nom de l'utilisateur : ");
    fgets(U->nom, sizeof(U->nom), stdin);
    U->nom[strcspn(U->nom, "\n")] = '\0'; // enlever le saut de ligne

    U->filemessage = InitFileMessage();
    U->pilenotification = InitPileNotification();
    U->amis = NULL;
    U->commentaire = NULL;
    U->historique = NULL;
    U->suivant = NULL;
    
    return U;
}
                                         
                                             
void Inscription(TableHachage *T ){  // Fonction d'insertion d'utilisateur dans la table 
    Utilisateur *U=CreerUtilisateur(); 
	int position= hachage (U);
	
	if(T->Table[position]==NULL){
		T->Table[position]=U;
	}else{
		Utilisateur *temp=T->Table[position];
		while(temp->suivant!=NULL){
			temp=temp->suivant;
		}
		temp->suivant=U;
		U->suivant=NULL;
	}
	
	char msg[100];
    sprintf(msg, "Bienvenue %s ! Vous etes desormais inscrit dans le reseau social.", U->nom);
    Notification (U , msg);
    printf("%s\n", msg);
 
}

void Gestion_Amis(Utilisateur* U) {  // Fonction qui permet de gerer les amis d'un utilisateur dans la table 
    Amis* a = (Amis *) malloc(sizeof(Amis));
    if (a == NULL) {
        printf("Memoire insuffisante !\n");
        return;
    }

    printf("Entrez le nom de l'ami a ajouter pour %s : ", U->nom);
    fgets(a->nom, sizeof(a->nom), stdin);
    a->nom[strcspn(a->nom, "\n")] = '\0'; // enlever le \n

    a->suivant = NULL;

    if (U->amis == NULL) { 
        U->amis = a; // premier ami
    } else {
        Amis* temp = U->amis;
        while (temp->suivant != NULL) {
            temp = temp->suivant;
        }
        temp->suivant = a;
    }


    char msg[100];
    sprintf(msg, "%s a ete ajoute a votre liste d'amis.", a->nom);
    Notification (U , msg);
}

bool EstDansLaTable(TableHachage *T , Utilisateur *U){ // Fonction qui permet de verifier si un utilisateur se trouve dans la table ou pas 
    if (T == NULL || U == NULL) return false;           // Cette fonction sera utilisée dans la fonction Gestion_Message
	int position =hachage (U);                         
	
	if(T->Table[position]==NULL){
		return false;
	}
	
	Utilisateur *temp=T->Table[position];
	
	while(temp!=NULL){
		if(temp==U){
			return true; 
		}else{
			temp=temp->suivant; 
		}
	}
	
	return false; 
}

void EnvoiMessage (Utilisateur *A , char *msg){ // Fonction qui permet à un utilisateur d'envoyer un message 
	                                              // Cette fonction sera utilisée dans la fonction Gestion_Message
	printf("Saisissez votre message:");        
	fgets(msg, 100, stdin);
    msg[strcspn(msg, "\n")] = '\0'; 
}

void RecuMessage(Utilisateur *A, Utilisateur *B, char *msg){   // Fonction qui permet à un utilisateur de recevoir les messages d'un autre utilisateur 
                                     // Cette fonction sera utilisée dans la fonction Gestion_Message
	EnvoiMessage (A, msg);                                   
	
	message *m =(message*)malloc(sizeof(message));
	if(m==NULL){
		printf("Memoire insuffisante !\n");
		return ; 
	}
	
	strcpy(m->str,msg);
	m->suivant=NULL; 
	
	if(B->filemessage->queue==NULL){
		B->filemessage->tete=m;
		B->filemessage->queue=m;  
	}else{
		B->filemessage->queue->suivant=m;
		B->filemessage->queue=m;
	}
	
}

 

void Gestion_Message(TableHachage *T, Utilisateur *Expediteur , Utilisateur *Destinataire, char *msg){ // Fonction qui permet d'envoie des messages entre 2 utilisateurs 

    if( !EstDansLaTable(T,Expediteur) || !EstDansLaTable(T,Destinataire) || msg ==NULL ){
       printf("Erreur : utilisateur(s) ou texte invalide.\n");
       return ; 
	}
	
	
	RecuMessage(Expediteur,Destinataire, msg) ;  // Appel à la fonction qui permet de recevoir un message envoyé 
	
	char msgE[100];
    sprintf(msgE, "Message bien envoye a %s.", Destinataire->nom);
    Notification (Expediteur , msgE);  // Notification que l'expediteur doit avoir  après l'envoie 
    
    char msgD[100];
    sprintf(msgD, "%s vous a envoye un message.", Expediteur->nom);
    Notification (Destinataire , msgD); // Notification que le destinataire doit récevoir après l'envoie de l'expediteur 
	 
	
}


void Gestion_Historique_Connexion(Utilisateur *U){  // Fonction qui permet de sauvegarder les dates de connexions d'un utilisateur 
	char msg[20]; 
	printf("Entrez votre date de connexion\n");
	printf("Veuillez suivre  ce modele <AAAA-MM-JJ-HH:MM>:");
	fgets(msg, sizeof(msg), stdin);
    msg[strcspn(msg, "\n")] = '\0';   
    
    if (strlen(msg) == 0) {
    printf("Date vide, historique non ajoute.\n");
    return;
    }

	
	Historique *h =(Historique*)malloc(sizeof(Historique));
	if(h==NULL){
		printf("Memoire insuffisante !\n");
		return ; 
	}
	
	strcpy(h->str,msg);
	h->precedent=h->suivant=NULL;
	
	if(U->historique==NULL){ // Gestion du premier historique dans la liste 
		U->historique=h;
	}else{
		Historique * temp =U->historique; 
		while(temp->suivant!=NULL){
			temp=temp->suivant;
		}
		
		h->precedent=temp;
		temp->suivant=h;
	}
	
	char notif[100];
    sprintf(notif, "Connexion enregistree a %s", msg);
    Notification(U, notif);
}


void AjouterCommentaire(Commentaire** racine, Utilisateur* auteur, Utilisateur* proprietaire, TableHachage* T) {
    Commentaire* nouveau = (Commentaire*)malloc(sizeof(Commentaire));
    if (!nouveau) {
        printf("Memoire insuffisante.\n");
        return;
    }

    strcpy(nouveau->auteur, auteur->nom);

    printf("Texte du commentaire : ");
    fgets(nouveau->texte, sizeof(nouveau->texte), stdin);
    nouveau->texte[strcspn(nouveau->texte, "\n")] = '\0';

    nouveau->premierFils = NULL;
    nouveau->suivant = NULL;

    if (*racine == NULL) {
        *racine = nouveau;
        printf("Commentaire ajoute a la racine.\n");

        if (proprietaire && strcmp(proprietaire->nom, auteur->nom) != 0) {
            char msg[150];
            sprintf(msg, "%s a commente votre publication.", auteur->nom);
            Notification(proprietaire, msg);
        }
        return;
    }

    printf("Voulez-vous repondre a un commentaire existant ? (oui/non) : ");
    char choix[10];
    fgets(choix, sizeof(choix), stdin);
    choix[strcspn(choix, "\n")] = '\0';

    if (strcmp(choix, "non") == 0) {
        Commentaire* temp = *racine;
        while (temp->suivant) temp = temp->suivant;
        temp->suivant = nouveau;
        printf("Commentaire ajoute au niveau principal.\n");

        if (proprietaire && strcmp(proprietaire->nom, auteur->nom) != 0) {
            char msg[150];
            sprintf(msg, "%s a commente votre publication.", auteur->nom);
            Notification(proprietaire, msg);
        }
    } else {
        printf("Entrez le texte exact du commentaire auquel repondre : ");
        char cible[100];
        fgets(cible, sizeof(cible), stdin);
        cible[strcspn(cible, "\n")] = '\0';

        // Nettoyage des espaces finaux
        for (int i = strlen(cible) - 1; i >= 0 && (cible[i] == '\n' || cible[i] == '\r' || cible[i] == ' '); i--) {
            cible[i] = '\0';
        }

        Commentaire* pile[100];
        int top = -1;

        if (*racine) pile[++top] = *racine;

        Commentaire* cibleCom = NULL;

        while (top >= 0) {
            Commentaire* courant = pile[top--];

            // Nettoyage aussi du texte du commentaire courant
            char cleanTexte[100];
            strcpy(cleanTexte, courant->texte);
            for (int i = strlen(cleanTexte) - 1; i >= 0 && (cleanTexte[i] == '\n' || cleanTexte[i] == '\r' || cleanTexte[i] == ' '); i--) {
                cleanTexte[i] = '\0';
            }

            if (strcmp(cleanTexte, cible) == 0) {
                cibleCom = courant;
                break;
            }

            if (courant->suivant) pile[++top] = courant->suivant;
            if (courant->premierFils) pile[++top] = courant->premierFils;
        }

        if (cibleCom) {
            if (cibleCom->premierFils == NULL) {
                cibleCom->premierFils = nouveau;
            } else {
                Commentaire* temp = cibleCom->premierFils;
                while (temp->suivant) temp = temp->suivant;
                temp->suivant = nouveau;
            }

            printf("Reponse ajoutee à \"%s\"\n", cible);

            if (T && strcmp(cibleCom->auteur, auteur->nom) != 0) {
                for (int i = 0; i < T->Taille; i++) {
                    Utilisateur* temp = T->Table[i];
                    while (temp) {
                        if (strcmp(temp->nom, cibleCom->auteur) == 0) {
                            char msg[150];
                            sprintf(msg, "%s a repondu à votre commentaire : \"%s\"", auteur->nom, cibleCom->texte);
                            Notification(temp, msg);
                            break;
                        }
                        temp = temp->suivant;
                    }
                }
            }

        } else {
            printf("Commentaire cible introuvable. Ajout annule.\n");
            free(nouveau);
        }
    }
}


void AfficherProfilUtilisateur(Utilisateur *U){
	printf("====Profil Utilisateur %s =====\n",U->nom);
	
	printf("\nListe d'amis:\n");
	if(U->amis==NULL){
		printf("Aucun ami pour l'instant !\n"); 
	}else{
		Amis *temp= U->amis;
	    while(temp!=NULL){
		   printf("-> %s\n",temp->nom);
		    temp=temp->suivant;
	    }
	}
	
	
	printf("\nHistorique de connexions (Du plus recent au plus ancien):\n");
	Historique *temp = U->historique;
    if (temp == NULL) {
       printf("Aucune historique de connexion pour l'instant !\n");
    } else {
        // Aller à la fin
        while (temp->suivant != NULL) {
           temp = temp->suivant;
        }
        // Affichage en remontant
        while (temp != NULL) {
           printf("-> %s\n", temp->str);
            temp = temp->precedent;
        }
    }


	printf("\nCommentaires sur votre publications:\n");
	if(U->commentaire==NULL){
		printf("Aucun commentaire pour l'instant!\n");
	}else{
		// Affichage récursif directement dans cette fonction
	    Commentaire* pile[100];
		int niveau[100];
		int top = -1;

		Commentaire* courant = U->commentaire;
		while (courant != NULL) {
			pile[++top] = courant;
			niveau[top] = 0;
			courant = courant->suivant;
		}

		while (top >= 0) {
			Commentaire* c = pile[top];
			int indent = niveau[top];
			top--;

			for (int i = 0; i < indent; i++) printf("    ");
			printf("- %s : %s\n", c->auteur, c->texte);

			Commentaire* enfant = c->premierFils;
			Commentaire* enfantsTemp[100];
			int count = 0;

			while (enfant != NULL) {
				enfantsTemp[count++] = enfant;
				enfant = enfant->suivant;
			}

			for (int i = count - 1; i >= 0; i--) {
				pile[++top] = enfantsTemp[i];
				niveau[top] = indent + 1;
			}
		}
	}
	
	printf("===================================================================\n");
}

void AfficherNotifications(Utilisateur *U) { // Fonction d'affichage des notifications d'un utilisateur
    if (U == NULL || U->pilenotification == NULL) {
        printf("Aucune notification disponible.\n");
        return;
    }

    printf("\n=== Vos Notifications ===\n");
    
    notifications *current = U->pilenotification->top;
    int count = 1;
    
    if (current == NULL) {
        printf("Aucune notification pour l'instant.\n");
    } else {
        while (current != NULL) {
            printf("%d. %s\n", count++, current->str);
            current = current->suivant;
        }
    }
    printf("=======================\n");
}

                              // Implementation des fonctions de liberation de Memoire 
                              
void LibererMessages(FileMessage* f){
	message *Asupprimer; 
	while(f->tete !=NULL){
		Asupprimer=f->tete;
		f->tete=f->tete->suivant;
		free(Asupprimer);
	}
}                              

void LibererAmis(Amis *a){
	Amis *Asupprimer ; 
	while(a!=NULL){
		Asupprimer=a;
		a=a->suivant;
		free(Asupprimer);
    }
}                              

void LibererNotifications(PileNotification* p){
    notifications *Asupprimer;
    while(p->top!=NULL){
	   	Asupprimer=p->top;
	   	p->top=p->top->suivant; 
	   	free(Asupprimer);
	}	
}                              

void LibererHistorique(Historique* h){
    Historique *Asupprimer;
    while(h!=NULL){
    	Asupprimer=h;
    	h=h->suivant;
    	free(Asupprimer);
	}
}

void LibererCommentaires(Commentaire* c){
	if (c == NULL) return;

    // Libérer les enfants récursivement
    LibererCommentaires(c->premierFils);

    // Libérer les frères récursivement
    LibererCommentaires(c->suivant);

    // Libérer le commentaire courant
    free(c);
}

void LibererUtilisateurs(TableHachage* T){
	for(int i=0;i<T->Taille;i++){
		if(T->Table[i]!=NULL){
			Utilisateur *temp=T->Table[i];
			while(temp!=NULL){
				Utilisateur *Asupprimer = temp; 
				LibererMessages(Asupprimer->filemessage);               // Appel aux fonctions de liberations de memoire 
				LibererAmis(Asupprimer->amis);                          // En vue de liberer la memoire de tous les propriétés de chaque utilisateur 
				LibererNotifications(Asupprimer->pilenotification);
				LibererHistorique(Asupprimer->historique);
				LibererCommentaires(Asupprimer->commentaire);
				temp=temp->suivant;
				free(Asupprimer);
			}
		}
	}
	
	free(T); //Liberation de memoire de la table de hachage 
}

                             // Implementation de la fonction Menu interactif 
void Menu(){  
	

    TableHachage *T = InitTableHachage();
    Utilisateur *utilisateurActuel = NULL;
    char buffer[100];
    int choix;

    do {
        printf("\n==== MENU RESEAU SOCIAL ====\n");
        printf("1. Inscription\n");
        printf("2. Se connecter\n");
        printf("3. Ajouter un ami\n");
        printf("4. Envoyer un message\n");
        printf("5. Ajouter un commentaire\n");
        printf("6. Afficher le profil\n");
        printf("7. Consulter les notifications\n");  
        printf("0. Quitter\n");
        printf("=============================\n");
        printf("Votre choix : ");
        scanf("%d", &choix);
        getchar(); // consommer le '\n'

        switch (choix) {
            case 1:
                Inscription(T);
                break;

            case 2:
                printf("Nom d'utilisateur : ");
                fgets(buffer, sizeof(buffer), stdin);
                buffer[strcspn(buffer, "\n")] = '\0';

                // Recherche de l'utilisateur
                utilisateurActuel = NULL;
                for (int i = 0; i < T->Taille; i++) {
                    Utilisateur *temp = T->Table[i];
                    while (temp != NULL) {
                        if (strcmp(temp->nom, buffer) == 0) {
                            utilisateurActuel = temp;
                            break;
                        }
                        temp = temp->suivant;
                    }
                }

                if (utilisateurActuel != NULL) {
                    printf("Connexion reussie en tant que %s\n", utilisateurActuel->nom);
                    Gestion_Historique_Connexion(utilisateurActuel);
                } else {
                    printf("Utilisateur introuvable.\n");
                }
                break;

            case 3:
                if (utilisateurActuel == NULL) {
                    printf("Veuillez vous connecter d'abord.\n");
                } else {
                    Gestion_Amis(utilisateurActuel);
                }
                break;

            case 4:
                if (utilisateurActuel == NULL) {
                    printf("Veuillez vous connecter d'abord.\n");
                } else {
                    printf("Nom du destinataire : ");
                    fgets(buffer, sizeof(buffer), stdin);
                    buffer[strcspn(buffer, "\n")] = '\0';

                    Utilisateur *dest = NULL;
                    for (int i = 0; i < T->Taille; i++) {
                        Utilisateur *temp = T->Table[i];
                        while (temp != NULL) {
                            if (strcmp(temp->nom, buffer) == 0) {
                                dest = temp;
                                break;
                            }
                            temp = temp->suivant;
                        }
                    }

                    if (dest == NULL) {
                        printf("Destinataire introuvable.\n");
                    } else {
                        char msg[100];
                        Gestion_Message(T, utilisateurActuel, dest, msg);
                    }
                }
                break;

            case 5:
                if (utilisateurActuel == NULL) {
                    printf("Veuillez vous connecter d'abord.\n");
                } else {
                    printf("Entrez le nom de l'utilisateur dont vous voulez commenter la publication : ");
                    fgets(buffer, sizeof(buffer), stdin);
                    buffer[strcspn(buffer, "\n")] = '\0';

                    Utilisateur *proprietaire = NULL;
                    for (int i = 0; i < T->Taille; i++) {
                        Utilisateur *temp = T->Table[i];
                        while (temp != NULL) {
                             if (strcmp(temp->nom, buffer) == 0) {
                                proprietaire = temp;
                                break;
                              }
                             temp = temp->suivant;
                        }
                    }

                   if (proprietaire == NULL) {
                      printf("Utilisateur non trouvé.\n");
                    } else {
                        AjouterCommentaire(&(proprietaire->commentaire), utilisateurActuel, proprietaire, T);
                    }
                }
                break;

            case 6:
                if (utilisateurActuel == NULL) {
                    printf("Veuillez vous connecter d'abord.\n");
                } else {
                    AfficherProfilUtilisateur(utilisateurActuel);
                }
                break;
                
             case 7:  // Nouveau cas pour les notifications
                if (utilisateurActuel == NULL) {
                    printf("Veuillez vous connecter d'abord.\n");
                } else {
                    AfficherNotifications(utilisateurActuel);
                }
                break;
            
            case 0:
                printf("Fermeture du programme...\n");
                LibererUtilisateurs(T);
                break;

            default:
                printf("Choix invalide.\n");
        }

    } while (choix != 0);


}
                           /* Implementations de quelques fonctions pour rendre jolie l'interface Console */
                        
void AttendreChargement() {  // La fonction de Chargement 
    printf("Chargement");
    for (int i = 0; i < 5; i++) {
        printf(".");
        fflush(stdout);
        Sleep(500); // Windows : 500 ms
    }
    printf("\n");
}

void AfficherTitre() { // La fonction qui va afficher le titre du programme 
    printf("\n%s", CYAN);
    printf("=====================================\n");
    printf("      BIENVENUE DANS MON RESEAU      \n");
    printf("=====================================\n");
    printf("%s", RESET);
}


int main(){ // Programme principale 

	system("color 0A");  // Fond noir (0), texte vert clair (A)
	
	AttendreChargement(); // Appel à la fonction de chargement du programme 
	
	AfficherTitre(); //  Appel à la fonction le titre du Programme
	
	Menu();  // Appel à la fonction Menu interactif 
	
	return 0; // Le programme s'est terminé avec succès 
	
}
