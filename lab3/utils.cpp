#include "utils.h"
#include <algorithm>

int countOccurrences(const std::vector<long long>& arr, long long x) {
    if (arr.empty()) return 0;
    
    // std::lower_bound i std::upper_bound działają na zasadzie wyszukiwania binarnego - O(log n)
    auto lower = std::lower_bound(arr.begin(), arr.end(), x);
    auto upper = std::upper_bound(arr.begin(), arr.end(), x);
    
    return std::distance(lower, upper);
}

int interpolationSearch(const std::vector<long long>& arr, long long x) {
    if (arr.empty()) return -1;

    int low = 0;
    int high = arr.size() - 1;

    // Specjalny warunek z zadania: jeśli wszystkie elementy tablicy są równe zadanej wartości
    if (arr.front() == x && arr.back() == x) {
        return 0;
    }

    while (low <= high && x >= arr[low] && x <= arr[high]) {
        if (low == high) {
            if (arr[low] == x) return low;
            return -1;
        }

        if (arr[high] == arr[low]) {
            if (arr[low] == x) return low;
            return -1;
        }

        // Używamy double do proporcji, aby zapobiec przepełnieniu (overflow)
        // Maksymalna różnica to 2^49, co bez problemu mieści się w precyzji double (53 bity)
        double proportion = (double)(x - arr[low]) / (double)(arr[high] - arr[low]);
        int pos = low + (int)((high - low) * proportion);

        if (arr[pos] == x) {
            return pos;
        }

        if (arr[pos] < x) {
            low = pos + 1;
        } else {
            high = pos - 1;
        }
    }
    return -1;
}

void removeDuplicates(std::vector<long long>& arr) {
    if (arr.empty()) return;
    
    int uniqueCount = 1;
    for (size_t i = 1; i < arr.size(); ++i) {
        if (arr[i] != arr[i - 1]) {
            arr[uniqueCount] = arr[i];
            uniqueCount++;
        }
    }
    // Przycięcie wektora do nowej, unikalnej liczby elementów
    arr.resize(uniqueCount);
}