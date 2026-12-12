# Escape from the Basement

Gra 2D w C++ z wykorzystaniem biblioteki **SFML**, inspirowana klimatem *The Binding of Isaac*. Gracz porusza się po piwnicznym pokoju, strzela w czterech kierunkach i walczy z przeciwnikami, którzy podążają w jego stronę.

## Sterowanie

* **Ruch postaci:** `W`, `A`, `S`, `D`
* **Strzelanie (4 kierunki):** strzałki (`↑`, `↓`, `←`, `→`)

## Architektura projektu

* `Sciana` (`Sciana.h`, `Sciana.cpp`) — statyczne przeszkody i granice pokoju.
* `Pocisk` (`Pocisk.h`, `Pocisk.cpp`) — pociski poruszające się z wykorzystaniem `dt`, sprawdzające kolizje ze ścianami i przeciwnikami.
* `Postac` (`Postac.h`, `Postac.cpp`) — ruch gracza, strzelanie z cooldownem, punkty życia (`HP`) oraz krótki czas nietykalności po otrzymaniu obrażeń.
* `Przeciwnik` (`Przeciwnik.h`, `Przeciwnik.cpp`) — przeciwnik podążający za graczem ze stałą prędkością, zadający obrażenia przy kontakcie i posiadający własne punkty życia.
* `main.cpp` — inicjalizacja okna, pętla główna gry, aktualizacja obiektów oraz renderowanie sceny.

## Etapy rozwoju

* **v0.1** — okno gry, pokój ze ścianami, ruch postaci i strzelanie w 4 kierunkach.
* **v0.2** *(aktualny)* — klasa `Przeciwnik`, system HP i nietykalności, walka pociskami oraz usuwanie pokonanych przeciwników.
* **v0.3** *(planowany)* — spawner fal przeciwników w pokoju i licznik pokonanych wrogów.
* Kolejne wersje — refaktoryzacja do klasy `Game`, menu główne z maszyną stanów oraz zapis i odczyt stanu gry z pliku.

## Kompilacja (przykład z SFML)

Kompilacja z poziomu katalogu głównego projektu (zależnie od zainstalowanej wersji SFML i ścieżek na systemie):

```bash
g++ -std=c++17 *.cpp -o gra -lsfml-graphics -lsfml-window -lsfml-system