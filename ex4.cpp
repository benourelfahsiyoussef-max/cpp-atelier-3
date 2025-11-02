#include <iostream>
#include <string>
using namespace std;

// CLASSE CLIENT
class Client {
private:
    int id;
    string nom;
    string prenom;

public:
    // Constructeur par défaut
    Client() : id(0), nom("Inconnu"), prenom("Inconnu") {
        cout << "Client par défaut créé." << endl;
    }

    // Constructeur avec paramètres
    Client(int i, string n, string p) : id(i), nom(n), prenom(p) {
        cout << "Client " << nom << " " << prenom << " créé." << endl;
    }

    // Constructeur de copie
    Client(const Client& c) {
        id = c.id;
        nom = c.nom;
        prenom = c.prenom;
        cout << "Client copié: " << nom << " " << prenom << endl;
    }

    // Destructeur
    ~Client() {
        cout << "Destruction du client: " << nom << " " << prenom << endl;
    }

    // Méthode d’affichage
    void afficher() const {
        cout << "Client [" << id << "] : " << nom << " " << prenom << endl;
    }
};

// CLASSE COMPTE
class Compte {
private:
    int numero;
    float solde;
    Client* client;                   // pointeur vers un objet Client
    static int nbComptes;             // compteur partagé entre tous les comptes

public:
    // Constructeur par défaut
    Compte() {
        numero = 0;
        solde = 0.0;
        client = new Client();        // allocation dynamique
        nbComptes++;
        cout << "Compte vide créé." << endl;
    }

    // Constructeur avec paramètres
    Compte(int num, float s, const Client& c) {
        numero = num;
        solde = s;
        client = new Client(c);       // copie du client passé en paramètre
        nbComptes++;
        cout << "Compte " << numero << " créé pour le client " << s << endl;
    }

    // Constructeur de copie
    Compte(const Compte& cp) {
        numero = cp.numero;
        solde = cp.solde;
        client = new Client(*cp.client);   // COPIE PROFONDE du client
        nbComptes++;
        cout << "Compte " << numero << " copié." << endl;
    }

    // Destructeur
    ~Compte() {
        delete client;    // libération de la mémoire du client
        nbComptes--;
        cout << "Compte " << numero << " détruit." << endl;
    }

    // Méthode d’affichage
    void afficher() const {
        cout << "Compte n°" << numero << " | Solde: " << solde << " € | ";
        client->afficher();
    }

    // Méthode statique pour afficher le nombre total de comptes
    static void afficherNbComptes() {
        cout << "Nombre total de comptes : " << nbComptes << endl;
    }

    // Accès au solde
    float getSolde() const { return solde; }
    void setSolde(float s) { solde = s; }
};

// Initialisation du membre statique
int Compte::nbComptes = 0;

// FONCTION UTILITAIRE
inline float calculInteret(float solde, float taux) {
    return solde + solde * taux / 100.0;
}

// PROGRAMME PRINCIPAL
int main() {
    cout << "=== Début du programme ===" << endl;

    // Création de clients
    Client c1(1, "Dupont", "Alice");
    Client c2(2, "Durand", "Bob");

    // Création de comptes
    Compte::afficherNbComptes();
    Compte compte1(1001, 1500.0, c1);
    Compte compte2(1002, 2300.0, c2);
    Compte::afficherNbComptes();

    // Copie d’un compte
    Compte compte3 = compte1;
    Compte::afficherNbComptes();

    // Affichage des comptes
    cout << "\n=== Informations des comptes ===" << endl;
    compte1.afficher();
    compte2.afficher();
    compte3.afficher();

    // Application d’un taux d’intérêt
    cout << "\n=== Application des intérêts ===" << endl;
    float nouveauSolde = calculInteret(compte1.getSolde(), 5.0);
    compte1.setSolde(nouveauSolde);
    compte1.afficher();

    // Suppression d’un compte (test du destructeur)
    cout << "\n=== Suppression d’un compte ===" << endl;
    {
        Compte compteTemp(1003, 500.0, c1);
        Compte::afficherNbComptes();
    } // compteTemp détruit ici automatiquement
    Compte::afficherNbComptes();

    cout << "=== Fin du programme ===" << endl;
    return 0;
}
