#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// tructucture pour un compte bancaire

typedef struct compte {
    char nom[50];
    double solde;
    struct compte* suivant;
} Compte;
// structure pour un client 
typedef struct client {
    char nom [50];
    int idclient;
    char prenom [50];
    Compte* comptes;
    struct client* suivant;
} Client;

// creation d'un new client

Client* creerClient(char* nom, char* prenom, int idclient) {
    Client* nouveauClient = (Client*)malloc(sizeof(Client));
    if (nouveauClient == NULL) {
        printf("Erreur d'allocation de mémoire pour le client.\n");
        return NULL;
    }
    nouveauClient->idclient = idclient;
    strcpy(nouveauClient->nom, nom);
    strcpy(nouveauClient->prenom, prenom);
    nouveauClient->comptes = NULL;
    return nouveauClient;
}
// inserer un nouveau client dans la liste des clients en ordre croissant d'idclient

void insererClient(Client** listeClients, Client* nouveauClient){
    if (*listeClients == NULL || (*listeClients)->idclient > nouveauClient->idclient) {
        nouveauClient->suivant = *listeClients;
        *listeClients = nouveauClient;
    } else {
        Client* current = *listeClients;
        while (current->suivant != NULL && current->suivant->idclient < nouveauClient->idclient) {
            current = current->suivant;
        }
        nouveauClient->suivant = current->suivant;
        current->suivant = nouveauClient;
    }
}

    //recherche d'un client par son identifiant 

Client* rechercherClient(Client* listeClients, int idclient) {
    Client* current = listeClients;
    while (current != NULL) {
        if (current->idclient == idclient) {
            return current;
        }
        current = current->suivant;
    }
    return NULL; // client non trouvé
}
     
    // fonction qui affiche les informations d'un client et de ses comptes

void afficherClient(Client* client) {
    if (client == NULL) {
        printf("Client non trouvé.\n");
        return;
    }
    printf("ID Client: %d\n", client->idclient);
    printf("Nom: %s\n", client->nom);
    printf("Prénom: %s\n", client->prenom);
    printf("Comptes:\n");
    Compte* currentCompte = client->comptes;
    while (currentCompte != NULL) {
        printf("  - Solde: %.2f\n", currentCompte->solde);
        currentCompte = currentCompte->suivant;
    }
}
    
    // fonction pour modifier les infos d'un client existant 

void modifierClient(Client* client, char* nouveauNom, char* nouveauPrenom) {
    if (client == NULL) {
        printf("Client non trouvé.\n");
        return;
    }else {
            strcpy(client->nom, nouveauNom);
            strcpy(client->prenom, nouveauPrenom);
            printf("Informations du client mises à jour avec succès.\n");
        }
    }    

    // fonction piur supprimer un client de la liste des clients

void supprimerClient(Client** listeClients, int idclient) {
    if (*listeClients == NULL) {
        printf("La liste des clients est vide.\n");
        return;
    }else {
            Client* current = *listeClients;
            Client* previous = NULL;
            while (current != NULL && current->idclient != idclient) {
                previous = current;
                current = current->suivant;
            }
        }
        Client* current = *listeClients;
            if (current == NULL) {
                printf("Client avec ID %d non trouvé.\n", idclient);
                return ;

                
            }

            

            // fonction pour compter le nombre de client  

int compterClients(Client* listeClients) {
        int count = 0;
        Client* current = listeClients;
        while (current != NULL) {
            count++;
            current = current->suivant;
        }
        return count;
    }

// fonction pour afficher tous les clients de la liste des clients

void afficherTousClients(Client* listeClients) {
    if (listeClients == NULL) {
        printf("Aucun client à afficher.\n");
        return;
    }else {
        Client* current = listeClients;
        while (current != NULL) {
            afficherClient(current);
            current = current->suivant;
        }
    }
}
    //  fonction pour libérer toute la mémoire allouée pour les clients et leurs comptes

void libererClients(Client* listeClients) {
    Client* current = listeClients;
    while (current != NULL) {
        Client* tempClient = current;
        current = current->suivant;
        Compte* currentCompte = tempClient->comptes;
      while (currentCompte != NULL) {
            Compte* tempCompte = currentCompte;
            currentCompte = currentCompte->suivant;
            free(tempCompte);
        }
        free(tempClient);
        listeClients = NULL;
    }

}

        

