def generuj_pliki_testowe():
    n = 1000
    q_count = 100
    
    # 1. Generowanie danych
    tablica = [i // 2 for i in range(n)]
    zapytania = [i * 5 - 2 for i in range(q_count)]
    
    # 2. Zapis in.txt
    with open("in_test.txt", "w") as f:
        f.write("1\n") # Ilość zestawów danych
        f.write(f"{n}\n")
        f.write(" ".join(map(str, tablica)) + "\n")
        f.write(f"{q_count}\n")
        f.write(" ".join(map(str, zapytania)) + "\n")
        
    # 3. Zapis out.txt
    with open("out_test.txt", "w") as f:
        wyniki = []
        for q in zapytania:
            if q == -2:
                wyniki.append("(0 -1)")
            else:
                wyniki.append(f"(2 {2 * q})")
                
        f.write(" ".join(wyniki) + "\n")
        
        # Wypisywanie po 50 elementów (maksymalnie 200 pierwszych po usunięciu duplikatów)
        for i in range(4):
            start = i * 50
            end = start + 50
            linia = " ".join(str(x) for x in range(start, end))
            f.write(linia + "\n")

if __name__ == "__main__":
    generuj_pliki_testowe()
    print("Wygenerowano pliki in_test.txt oraz out_test.txt")