# Gra Arkanoid w C++ (SFML 3)
## Uruchomienie
Do działania menu potrzebny jest plik `arial.ttf` w folderze projektu. Program kompiluje się komendą:

g++ -std=c++17 main.cpp Game.cpp Menu.cpp GameState.cpp Wyniki.cpp Paletka.cpp Pilka.cpp Stone.cpp -o gra -I/opt/homebrew/include -L/opt/homebrew/lib -lsfml-graphics -lsfml-window -lsfml-system

## Jak to działa

Po uruchomieniu programu pojawia się menu z czterema pozycjami: Nowa gra, Wczytaj gre, Ostatnie wyniki i Wyjscie. Po menu poruszamy się strzałkami w górę i w dół, a wybraną pozycję zatwierdzamy klawiszem Enter.

Po wybraniu "Nowa gra" zaczyna się rozgrywka. Paletką sterujemy klawiszami A i D albo strzałkami w lewo i w prawo. Piłka sama odbija się od ścian, sufitu i paletki, a gdy uderzy w blok, zabiera mu jedno życie. Bloki mają od jednego do trzech żyć, ich kolor zależy od tego, ile im zostało, a zniszczony blok znika z planszy. Jeśli piłka spadnie poniżej paletki, w konsoli pojawia się napis "MISS! KONIEC GRY", wynik partii zostaje zapisany, a program wraca do menu. Klawisz Escape w trakcie gry też wraca do menu, ale wtedy wynik nie jest zapisywany, bo partia nie została dokończona.

W trakcie gry klawiszem F5 (na MacBooku Fn + F5) można zapisać stan gry do pliku `zapis.txt`. Zapisywana jest pozycja paletki, pozycja i prędkość piłki oraz lista bloków, które jeszcze nie zostały zniszczone. Później w menu wystarczy wybrać "Wczytaj gre", a rozgrywka wróci dokładnie do tego miejsca. Jeśli zapisu nie ma albo plik jest uszkodzony, w konsoli pojawia się komunikat i gra pozostaje bez zmian.

"Ostatnie wyniki" pokazują pięć ostatnich partii, od najnowszej. Wynikiem partii jest liczba zbitych bloków, a wszystkie wyniki są dopisywane do pliku `wyniki.txt`, więc zostają także po zamknięciu programu. Z ekranu wyników wracamy do menu klawiszem Escape. "Wyjscie" zamyka program.

## Budowa programu

Program jest podzielony na klasy, a każda ma osobny plik nagłówkowy `.h` (co klasa potrafi) i `.cpp` (jak to robi). `main.cpp` tworzy okno, uruchamia pętlę główną i pilnuje, w jakim stanie jest program: w menu, w grze, na ekranie wyników albo przy wyjściu. Klasa `Game` zawiera całą logikę rozgrywki, czyli ruch, kolizje i usuwanie bloków, a także zapis i wczytanie gry. Klasa `Menu` odpowiada za napisy i podświetlanie wybranej pozycji. `Paletka`, `Pilka` i `Stone` to pojedyncze elementy gry, przy czym `Stone` dziedziczy po `sf::RectangleShape`. Klasa `GameState` jest "zdjęciem" gry złożonym z samych liczb, które da się zapisać do pliku i odczytać z niego, a klasa `Wyniki` obsługuje listę wyników.

Pliki `zapis.txt` i `wyniki.txt` powstają podczas grania i nie ma ich w repozytorium. 
