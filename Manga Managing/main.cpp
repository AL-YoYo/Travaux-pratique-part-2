#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <fstream>
#include <algorithm>      // [MODIF] Ajouté pour utiliser std::sort
#include <nlohmann/json.hpp> // [MODIF] Inclusion de la bibliothèque nlohmann/json

using namespace std;
using json = nlohmann::json; // [MODIF] Alias pour simplifier l'écriture

struct Manga {
    int id;
    string titre;
    int chapitres;
    double score;
};

/*
// [MODIF] Ancienne fonction mise en commentaire en attendant de valider la nouvelle lecture
string valeur(const string& obj, const string& cle) { ... }
*/

int main() {
    vector<Manga> liste;

    ifstream fichier("mangas.json");
    if (!fichier.is_open()) {
        cerr << "Erreur : impossible d'ouvrir mangas.json" << endl;
        return 1;
    }

    // [MODIF] Remplacement du stringstream par json::parse() avec gestion d'erreur de syntaxe
    json j;
    try {
        j = json::parse(fichier);
    }
    catch (const json::parse_error& e) {
        cerr << "Erreur de syntaxe JSON (parsing) : " << e.what() << endl;
        return 1;
    }
    fichier.close();

    // [MODIF] Vérification que la clé "data" existe bien et que c'est un tableau
    if (!j.contains("data") || !j["data"].is_array()) {
        cerr << "Erreur : la cle 'data' est absente ou n'est pas un tableau." << endl;
        return 1;
    }

    // [MODIF] Parcours direct des objets du tableau JSON au lieu de chercher les accolades '{' et '}'
    for (const auto& item : j["data"]) {
        if (!item.is_object()) {
            cerr << "Avertissement : element ignore car ce n'est pas un objet JSON." << endl;
            continue;
        }

        Manga m;

        // [MODIF] Vérification de l'existence et du type entier de "mal_id" (champ obligatoire)
        if (item.contains("mal_id") && item["mal_id"].is_number_integer()) {
            m.id = item["mal_id"].get<int>();
        } else {
            cerr << "Avertissement : manga ignore (mal_id manquant ou type incorrect)." << endl;
            continue;
        }

        // [MODIF] Vérification du type chaîne de "title" avec valeur par défaut si absent/invalide
        if (item.contains("title") && item["title"].is_string()) {
            m.titre = item["title"].get<string>();
        } else {
            m.titre = "Titre inconnu";
        }

        // [MODIF] Gestion de "chapters" : vérifie s'il est présent, non-null et de type entier
        if (item.contains("chapters") && !item["chapters"].is_null()) {
            if (item["chapters"].is_number_integer()) {
                m.chapitres = item["chapters"].get<int>();
            } else {
                cerr << "Info (ID " << m.id << ") : type incorrect pour 'chapters', valeur par defaut (-1)." << endl;
                m.chapitres = -1;
            }
        } else {
            m.chapitres = -1;
        }

        // [MODIF] Gestion de "score" : vérifie s'il est présent, non-null et numérique (entier ou décimal)
        if (item.contains("score") && !item["score"].is_null()) {
            if (item["score"].is_number()) {
                m.score = item["score"].get<double>();
            } else {
                cerr << "Info (ID " << m.id << ") : type incorrect pour 'score', valeur par defaut (0.0)." << endl;
                m.score = 0.0;
            }
        } else {
            m.score = 0.0;
        }

        liste.push_back(m);
    }

    // [MODIF] Ajout du tri imbriqué : Score décroissant, puis Titre alphabétique en cas d'égalité
    sort(liste.begin(), liste.end(), [](const Manga& a, const Manga& b) {
        if (a.score != b.score) {
            return a.score > b.score;
        }
        return a.titre < b.titre;
    });

    cout << left
         << setw(8) << "ID"
         << setw(38) << "Titre"
         << setw(10) << "Chap."
         << "Score\n";

    cout << string(66, '-') << "\n";

    for (const auto& m : liste) {
        string titreAffiche = (m.titre.size() > 35)
                              ? m.titre.substr(0, 32) + "..."
                              : m.titre;

        cout << left
             << setw(8) << m.id
             << setw(38) << titreAffiche
             << setw(10) << (m.chapitres < 0
                             ? string("?")
                             : to_string(m.chapitres))
             << fixed << setprecision(2)
             << m.score << "\n";
    }

    cout << "\nTotal charge : "
         << liste.size()
         << " mangas.\n";

    return 0;
}
