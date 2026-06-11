#include <iostream>
#include <vector>
#include <fstream>
#include <string>

using namespace std;

// Funkcja do zapisywania aktualnego podzbioru do pliku
void saveSubsetToFile(const vector<int>& A, int k, ofstream& file) {
    for (int i = 1; i <= k; ++i) {
        file << A[i];
        if (i < k) file << " "; // Odstęp między liczbami
    }
    file << "\n";
}

// Główna funkcja realizująca algorytm z pseudokodu
void generateCombinations(int n, int k, const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "Blad: Nie mozna otworzyc pliku do zapisu!" << endl;
        return;
    }

    // Tablica A o rozmiarze k + 1, aby używać indeksów 1..k jak w pseudokodzie
    vector<int> A(k + 1);

    // Inicjalizacja: tworzymy pierwszy podzbiór {1, 2, ..., k}
    for (int i = 1; i <= k; ++i) {
        A[i] = i;
    }

    int p = k;

    while (p >= 1) {
        saveSubsetToFile(A, k, file);

        // Sprawdzamy, czy ostatni element osiągnął wartość maksymalną (n)
        if (A[k] == n) {
            p = p - 1; // Jeśli tak, cofamy się (szukamy elementu do zmiany)
        } else {
            p = k;     // Jeśli nie, operujemy na ostatnim elemencie
        }

        // Aktualizacja elementów podzbioru
        if (p >= 1) {
            // Pętla od k w dół do p (słowo "downto" z pseudokodu)
            for (int i = k; i >= p; --i) {
                A[i] = A[p] + i - p + 1;
            }
        }
    }

    file.close();
    cout << "Sukces! Wygenerowano wszystkie " << k << "-elementowe podzbiory." << endl;
    cout << "Wynik znajduje sie w pliku: " << filename << endl;
}

int main() {
    int n, k;

    cout << "Podaj n (ilosc wszystkich elementow zbioru): ";
    cin >> n;
    
    cout << "Podaj k (ilosc elementow w podzbiorze): ";
    cin >> k;

    if (k <= 0 || k >= n) {
        cerr << "Blad: Upewnij sie, ze zachodzi warunek 0 < k < n!" << endl;
        return 1;
    }

    generateCombinations(n, k, "podzbiory.txt");

    return 0;
}