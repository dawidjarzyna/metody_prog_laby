#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include "utils.h"

using namespace std;

int main() {
    ifstream in("in1.txt");
    ofstream out("out.txt");

    if (!in.is_open()) {
        cerr << "Blad: Nie mozna otworzyc pliku in.txt. Upewnij sie, ze istnieje w katalogu." << endl;
        return 1;
    }

    int num_datasets;
    if (!(in >> num_datasets)) return 0;

    for (int d = 0; d < num_datasets; ++d) {
        int n;
        in >> n;
        vector<long long> arr(n);
        for (int i = 0; i < n; ++i) {
            in >> arr[i];
        }

        int q;
        in >> q;
        vector<long long> queries(q);
        for (int i = 0; i < q; ++i) {
            in >> queries[i];
        }

        // Wykonywanie zapytań
        for (int i = 0; i < q; ++i) {
            long long x = queries[i];
            int count = countOccurrences(arr, x);
            int index = interpolationSearch(arr, x);
            
            out << "(" << count << " " << index << ")";
            if (i < q - 1) out << " ";
        }
        out << "\n";

        // c) Usuwanie duplikatów
        removeDuplicates(arr);

        // Wypisywanie max 200 elementów, po 50 w linii
        int elements_to_print = min((int)arr.size(), 200);
        for (int i = 0; i < elements_to_print; ++i) {
            out << arr[i];
            
            // Nowa linia co 50 elementów lub na samym końcu wypisywanej partii
            if (i == elements_to_print - 1 || (i + 1) % 50 == 0) {
                out << "\n";
            } else {
                out << " ";
            }
        }
    }

    in.close();
    out.close();
    cout << "Przetwarzanie zakonczone. Wyniki zapisano w out.txt" << endl;

    return 0;
}