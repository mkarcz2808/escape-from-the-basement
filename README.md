# Escape from the Basement

Gra 2D typu **Arena Survival** w C++ z użyciem biblioteki **SFML**, inspirowana klimatem *The Binding of Isaac*. Gracz porusza się po pojedynczym pokoju (arenie), strzela w czterech kierunkach, odpiera kolejne fale przeciwników i walczy o jak najwyższy wynik.

## Funkcje

* **Tryb areny survival:** jeden pokój ze ścianami, spawner przeciwników pojawiających się w bezpiecznej odległości od gracza oraz rosnące tempo rozgrywki (co 5. pokonany przeciwnik pojawia się mocniejszy wariant).
* **Walka i system HP:** poruszanie postacią, strzelanie z cooldownem, punkty życia gracza oraz krótki czas nietykalności po trafieniu.
* **Menu główne i maszyna stanów (`GameState`):** przełączanie między stanami `Menu`, `Playing`, `Scores` oraz `Exiting`.
* **Tabela ostatnich wyników:** zliczanie pokonanych przeciwników i podgląd ostatnich rezultatów w menu.
* **Zapis i odczyt stanu gry:** migawka stanu rozgrywki (`StanGry`) z serializacją do pliku tekstowego `zapis.txt` (pozycja i HP gracza, wynik, liczniki spawnera oraz aktywni przeciwnicy).

## Sterowanie

### W grze (`Playing`)
* **Ruch postaci:** `W`, `A`, `S`, `D`
* **Strzelanie (4 kierunki):** strzałki (`↑`, `↓`, `←`, `→`)
* **Zapis gry:** `F5` (zapisuje stan do `zapis.txt`)
* **Powrót do menu:** `ESC`

### W menu i wynikach
* **Nawigacja:** `↑` / `↓`
* **Wybór opcji / powrót z wyników:** `Enter`
* **Powrót z wyników:** `ESC`

## Architektura projektu

* `main.cpp` — inicjalizacja okna, maszyna stanów (`enum class GameState`), obsługa zdarzeń oraz renderowanie aktywnego widoku.
* `Game` (`Game.h`, `Game.cpp`) — główna logika areny, zarządzanie wskaźnikiem na gracza (`Postac*`), wektorami pocisków i przeciwników, spawner, `update()` oraz `render(sf::RenderTarget&)`.
* `Menu` (`Menu.h`, `Menu.cpp`) — menu główne (`Nowa gra`, `Wczytaj gre`, `Ostatnie wyniki`, `Wyjscie`) i nawigacja po opcjach.
* `StanGry` (`StanGry.h`, `StanGry.cpp`) — struktura `PrzeciwnikData` oraz metody `capture()`, `saveToFile()`, `loadFromFile()` i `apply()`.
* `Postac` (`Postac.h`, `Postac.cpp`) — ruch gracza, strzelanie, HP, nietykalność oraz gettery/settery stanu.
* `Przeciwnik` (`Przeciwnik.h`, `Przeciwnik.cpp`) — podążanie za graczem, zadawanie obrażeń, HP oraz prędkość ruchu.
* `Pocisk` (`Pocisk.h`, `Pocisk.cpp`) — lot pocisku oraz sprawdzanie kolizji ze ścianami i przeciwnikami.
* `Sciana` (`Sciana.h`, `Sciana.cpp`) — granice areny i kolizje.

## Wymagania i uruchomienie

* Biblioteka **SFML** (zgodna z konfiguracją projektu).
* Plik czcionki **`arial.ttf`** umieszczony w katalogu roboczym, z którego uruchamiany jest program (wymagany dla `Menu` oraz ekranu `Ostatnie wyniki`).

Przykładowa kompilacja z katalogu głównego projektu:

```bash
g++ -std=c++17 *.cpp -o gra -lsfml-graphics -lsfml-window -lsfml-system
```

## Historia wersji

* **v0.1** — okno gry, pokój ze ścianami, ruch postaci i strzelanie w 4 kierunkach.
* **v0.2** — klasa `Przeciwnik`, system HP i nietykalności, walka pociskami.
* **v0.3** — arena survival z jednym pokojem, spawnerem przeciwników i licznikiem wyniku.
* **v0.4** — wydzielenie klasy `Game`, integracja `Menu` oraz maszyna stanów (`Menu`, `Playing`, `Scores`, `Exiting`).
* **v0.5** *(wersja końcowa)* — klasa `StanGry`, zapis/odczyt gry (`F5` oraz opcja „Wczytaj gre” w menu).