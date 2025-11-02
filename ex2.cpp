#include <iostream>
#include <cstring>
using namespace std;

// Définition de la classe Fichier
class Fichier {
private:
    char* P;      // pointeur vers la zone mémoire du fichier
    int longueur; // taille du fichier en octets

public:
    // Constructeur
    Fichier() {
        P = nullptr;
        longueur = 0;
        cout << "Constructeur: Fichier créé." << endl;
    }

    // Méthode Creation
    void Creation(int taille) {
        longueur = taille;
        P = new char[longueur];   // allocation dynamique
        cout << "Mémoire allouée pour " << longueur << " octets." << endl;
    }

    // Méthode Remplit
    void Remplit() {
        if (P == nullptr) {
            cout << "Erreur: mémoire non allouée !" << endl;
            return;
        }
        // On remplit la zone mémoire avec des caractères arbitraires
        for (int i = 0; i < longueur; i++)
            P[i] = 'A' + (i % 26); // lettres A..Z répétées

        cout << "Zone mémoire remplie avec des valeurs arbitraires." << endl;
    }

    // Méthode Affiche
    void Affiche() const {
        if (P == nullptr) {
            cout << "Rien à afficher (fichier vide)." << endl;
            return;
        }
        cout << "Contenu du fichier en mémoire : ";
        for (int i = 0; i < longueur; i++)
            cout << P[i];
        cout << endl;
    }

    // Destructeur
    ~Fichier() {
        if (P != nullptr) {
            delete[] P;  // libération de la mémoire allouée
            cout << "Destructeur: mémoire libérée." << endl;
        } else {
            cout << "Destructeur: aucune mémoire à libérer." << endl;
        }
    }
};

// Programme principal
int main() {
    cout << "=== Début du programme ===" << endl;

    // Création dynamique d’un objet Fichier
    Fichier* f = new Fichier();

    // Utilisation des méthodes
    f->Creation(20);   // alloue 20 octets
    f->Remplit();       // remplit avec des lettres
    f->Affiche();       // affiche le contenu

    // Suppression de l’objet (appel automatique du destructeur)
    delete f;

    cout << "=== Fin du programme ===" << endl;
    return 0;
}
