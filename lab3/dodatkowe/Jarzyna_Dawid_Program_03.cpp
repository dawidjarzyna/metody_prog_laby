#include <iostream>
#include <vector>
#include <fstream>
#include <string>

using namespace std;

// Funkcja odpowiedzialna za wypisanie pojedynczego podziału do pliku
void wypiszPodzial(const vector<int>& S, const vector<int>& R, int d, ofstream& file) {
    bool pierwszy = true;
    
    // Iterujemy po wszystkich unikalnych składnikach
    for (int i = 1; i <= d; ++i) {
        // R[i] określa, ile razy dany składnik S[i] występuje w podziale
        for (int j = 0; j < R[i]; ++j) {
            if (!pierwszy) {
                file << " "; // Odstęp między liczbami dla czytelności
            }
            file << S[i];
            pierwszy = false;
        }
    }
    file << "\n";
}

// Główna funkcja generująca podziały liczby n
void generujPodzialy(int n, const string& nazwaPliku) {
    ofstream file(nazwaPliku);
    if (!file.is_open()) {
        cerr << "Blad: Nie mozna otworzyc pliku do zapisu!" << endl;
        return;
    }

    // Tablice S i R indeksowane od 1 do n
    // S przechowuje wartości składników, R przechowuje ich krotności (ilość wystąpień)
    vector<int> S(n + 1, 0);
    vector<int> R(n + 1, 0);

    // Inicjalizacja - pierwszy podział (sama liczba n)
    S[1] = n; 
    R[1] = 1; 
    int d = 1;

    // Wypisz pierwszy podział
    wypiszPodzial(S, R, d, file);

    // Szukaj następnego podziału dopóki największy składnik jest większy od 1
    while (S[1] > 1) {
        int sum = 0; // suma usuniętych składników
        
        // Jeśli ostatni składnik to 1, usuń wszystkie jedynki
        if (S[d] == 1) {
            sum = sum + R[d];
            d = d - 1;
        }
        
        // Zmniejsz krotność ostatniego składnika i dodaj jego wartość do sumy
        sum = sum + S[d];
        R[d] = R[d] - 1;
        
        // Zmienna L to nowy, mniejszy składnik (w pseudokodzie małe 'l')
        int L = S[d] - 1;

        // Jeśli po zmniejszeniu krotności coś zostało, przechodzimy na nową pozycję
        if (R[d] > 0) {
            d = d + 1;
        }

        // Rozdzielenie zgromadzonej sumy na nowe składniki o wielkości L
        S[d] = L;
        R[d] = sum / L; // div - dzielenie całkowitoliczbowe
        
        L = sum % L;

        // Dodaj ostatni składnik równy reszcie (jeśli reszta istnieje)
        if (L != 0) {
            d = d + 1;
            S[d] = L;
            R[d] = 1;
        }

        wypiszPodzial(S, R, d, file);
    }

    file.close();
    cout << "Sukces! Wygenerowano podzialy liczby " << n << " do pliku: " << nazwaPliku << endl;
}

int main() {
    int n;

    cout << "Podaj liczbe n (do wygenerowania jej podzialow): ";
    if (!(cin >> n) || n <= 0) {
        cerr << "Blad: n musi byc liczba calkowita wieksza od 0." << endl;
        return 1;
    }

    generujPodzialy(n, "podzialy.txt");

    return 0;
}