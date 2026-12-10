#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
#include <sstream>

using namespace std;

// Struktura, kurioje saugomas patiekalo pavadinimas ir jo kaina
struct MeniuPatiekalas {
    string patiekaloPavadinimas;
    double patiekaloKaina;
};

// Funkciju aprasymai
void nuskaitytiDuomenis(vector<MeniuPatiekalas>& meniuSarasas);
void rodytiMeniu(vector<MeniuPatiekalas> meniuSarasas);
void spausdintiSaskaita(vector<MeniuPatiekalas> meniuSarasas, vector<int> kiekiai);

int main() {
    system("chcp 65001 > nul");

    vector<MeniuPatiekalas> meniuSarasas;
    vector<int> kiekiai;

    // Nuskaitome meniu is failo
    nuskaitytiDuomenis(meniuSarasas);

    // Patikriname, ar pavyko nuskaityti meniu
    if (meniuSarasas.empty()) {
        cout << "Meniu nepavyko nuskaityti." << endl;
        return 0;
    }

    // Parodome restorano meniu
    rodytiMeniu(meniuSarasas);

    // Sukuriame vietas uzsakytu porciju kiekiams saugoti
    kiekiai.resize(meniuSarasas.size(), 0);

    int pasirinkimas;
    int kiekis;

    // Leidziame rinktis patiekalus tol, kol pasirenkamas 0
    do {
        cout << "Pasirinkite patiekalo numeri (0 - baigti): ";
        cin >> pasirinkimas;

        if (pasirinkimas == 0) {
            cout << "Uzsakymas baigtas." << endl;
        }
        // Patikriname, ar pasirinktas numeris yra teisingas
        else if (pasirinkimas < 1 || pasirinkimas > meniuSarasas.size()) {
            cout << "Neteisingas patiekalo numeris. Galima rinktis nuo 1 iki "
                 << meniuSarasas.size() << "." << endl;
        }
        else {
            // Klausiame, kiek porciju norima uzsisakyti
            do {
                cout << "Iveskite porciju kieki: ";
                cin >> kiekis;

                if (kiekis <= 0) {
                    cout << "Porciju kiekis turi buti didesnis uz 0."
                         << endl;
                }

            } while (kiekis <= 0);

            // Pridedame pasirinkta kieki prie uzsakymo
            kiekiai[pasirinkimas - 1] += kiekis;

            cout << "Uzsakymas priimtas." << endl;
        }

    } while (pasirinkimas != 0);

    // Apskaiciuojame ir parodome galutine saskaita
    spausdintiSaskaita(meniuSarasas, kiekiai);

    return 0;
}

// Funkcija nuskaito patiekalus ir ju kainas is meniu.txt failo
void nuskaitytiDuomenis(vector<MeniuPatiekalas>& meniuSarasas) {
    ifstream failas("meniu.txt");

    // Patikriname, ar pavyko atidaryti faila
    if (!failas) {
        cout << "Nepavyko atidaryti meniu.txt failo." << endl;
        return;
    }

    string eilute;

        // Praleidziame pirma eilute, kurioje parasyti stulpeliu pavadinimai
        getline(failas, eilute);

        // Skaitome likusias eilutes
         while (getline(failas, eilute)) {
        string pavadinimas;
        string kaina;

        // Atskiriame patiekalo pavadinima nuo kainos
        stringstream eilutesDuomenys(eilute);

        if (getline(eilutesDuomenys, pavadinimas, ',') &&
            getline(eilutesDuomenys, kaina)) {

            MeniuPatiekalas patiekalas;

            patiekalas.patiekaloPavadinimas = pavadinimas;
            patiekalas.patiekaloKaina = stod(kaina);

            // Pridedame patiekala i meniu sarasa
            meniuSarasas.push_back(patiekalas);
        }
    }

    failas.close();
}

// Funkcija parodo visus meniu patiekalus
void rodytiMeniu(vector<MeniuPatiekalas> meniuSarasas) {
    cout << endl;
    cout << "Sveiki atvyke i restorana!" << endl;
    cout << "========== PUSRYCIU MENIU ==========" << endl;

    // Kainas rodome su dviem skaiciais po kablelio
    cout << fixed << setprecision(2);

    for (int i = 0; i < meniuSarasas.size(); i++) {
        cout << i + 1 << ". "
             << meniuSarasas[i].patiekaloPavadinimas << " - "
             << meniuSarasas[i].patiekaloKaina << " EUR" << endl;
    }

    cout << endl;
    cout << "Pasirinkite patiekalo numeri." << endl;
    cout << "Iveskite 0, kai baigsite uzsakyma." << endl;
    cout << endl;
}

// Funkcija apskaiciuoja saskaita ir ja parodo ekrane bei issaugo faile
void spausdintiSaskaita(vector<MeniuPatiekalas> meniuSarasas, vector<int> kiekiai) {
    ofstream failas("saskaita.txt");

    // Patikriname, ar pavyko sukurti saskaitos faila
    if (!failas) {
        cout << "Nepavyko sukurti saskaita.txt failo." << endl;
        return;
    }

    double tarpineSuma = 0;

    //pinigu sumos rodomos su dviem skaiciais po kablelio
    cout << fixed << setprecision(2);
    failas << fixed << setprecision(2);

    cout << endl;
    cout << "========== SASKAITA ==========" << endl;
    failas << "========== SASKAITA ==========" << endl;

    // Einame per visus patiekalus ir apskaiciuojame ju kainas
    for (int i = 0; i < meniuSarasas.size(); i++) {
        if (kiekiai[i] > 0) {
            double eilutesSuma = meniuSarasas[i].patiekaloKaina * kiekiai[i];
            tarpineSuma += eilutesSuma;

            cout << kiekiai[i] << " x "
                 << meniuSarasas[i].patiekaloPavadinimas << " - "
                 << eilutesSuma << " EUR" << endl;

            failas << kiekiai[i] << " x "
                   << meniuSarasas[i].patiekaloPavadinimas << " - "
                   << eilutesSuma << " EUR" << endl;
        }
    }

    // Apskaiciuojame PVM ir galutine suma
    double pvm = tarpineSuma * 0.21;
    double galutineSuma = tarpineSuma + pvm;

    cout << "Tarpine suma: " << tarpineSuma << " EUR" << endl;
    cout << "Mokesciai (21%): " << pvm << " EUR" << endl;
    cout << "Galutine suma: " << galutineSuma << " EUR" << endl;

    failas << "Tarpine suma: " << tarpineSuma << " EUR" << endl;
    failas << "Mokesciai (21%): " << pvm << " EUR" << endl;
    failas << "Galutine suma: " << galutineSuma << " EUR" << endl;

    failas.close();

    cout << endl;
    cout << "Saskaita issaugota faile saskaita.txt" << endl;
}