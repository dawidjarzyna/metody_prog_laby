#ifndef UTILS_H
#define UTILS_H

#include <vector>

// a) Oblicza liczbę wystąpień wartości w czasie O(log n)
int countOccurrences(const std::vector<long long>& arr, long long x);

// b) Zwraca indeks elementu korzystając z wyszukiwania interpolacyjnego
int interpolationSearch(const std::vector<long long>& arr, long long x);

// c) Usuwa duplikaty w czasie O(n) i modyfikuje oryginalną tablicę
void removeDuplicates(std::vector<long long>& arr);

#endif