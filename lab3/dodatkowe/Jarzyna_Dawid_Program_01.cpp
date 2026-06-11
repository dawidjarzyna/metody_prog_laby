#include <iostream>
#include <vector>
#include <fstream>
#include <string>

using namespace std;

// Funkcja odpowiedzialna za zapisanie pojedynczego podzbioru (ciągu binarnego) do pliku
void saveSubsetToFile(const vector<int>& B, int n, ofstream& file) {
    // Zapisujemy elementy od indeksu 1 do n
    for (int k = 1; k <= n; ++k) {
        file << B[k];
        // Dodajemy spację między cyframi dla lepszej czytelności (opcjonalne)
        if (k < n) file << " "; 
    }
    file << "\n";
}

// Główna funkcja generująca ciąg podzbiorów wg algorytmu Kodów Graya
void generateSubsets(int n, const string& filename) {
    // Otwieramy plik do zapisu
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "Blad: Nie mozna otworzyc pliku do zapisu!" << endl;
        return;
    }

    // Tworzymy wektor o rozmiarze n+1 wypełniony zerami. 
    // Indeks 0 ignorujemy, aby operować na indeksach 1..n tak jak w pseudokodzie.
    vector<int> B(n + 1, 0); 
    
    int i = 0; // i = liczba dotychczas wygenerowanych podzbiorów
    int p, j;

    do {
        // Wypisz aktualny stan tablicy (podzbiór) do pliku
        saveSubsetToFile(B, n, file);

        i = i + 1;
        p = 1;
        j = i;

        // Szukamy pozycji 'p', na której nastąpi zmiana elementu.
        // Dzielimy j przez 2 dopóki jest parzyste, zwiększając p.
        while (j % 2 == 0) {
            j = j / 2;
            p = p + 1;
        }

        // Zmiana wartości na wyliczonej pozycji (0 na 1, lub 1 na 0)
        // Wykonujemy tylko jeśli p nie przekroczyło n
        if (p <= n) {
            B[p] = 1 - B[p]; 
        }

    // Pętla kończy się, gdy pozycja do zmiany 'p' przekroczy rozmiar zbioru 'n'
    } while (p <= n);

    file.close();
    cout << "Sukces! Wygenerowano podzbiory do pliku: " << filename << endl;
}

int main() {
    int n;
    cout << "Podaj ilosc elementow zbioru (n): ";
    if (!(cin >> n) || n <= 0) {
        cerr << "Blad: n musi byc liczba calkowita wieksza od 0." << endl;
        return 1;
    }

    generateSubsets(n, "wynik.txt");

    return 0;
}