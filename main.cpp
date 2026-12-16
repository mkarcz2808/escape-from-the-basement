#include "Pocisk.h"
#include "Sciana.h"
#include "Postac.h"
#include "Przeciwnik.h"
#include <string>
#include <cstdlib>
#include <ctime>

int main()
{
    srand(std::time(NULL));

    const float szerokoscOkna = 1000.f;
    const float wysokoscOkna = 700.f;
    const float gruboscSciany = 50.f;

    sf::RenderWindow window(sf::VideoMode({(unsigned)szerokoscOkna, (unsigned)wysokoscOkna}), "Escape from the Basement - Etap 3");
    window.setFramerateLimit(60);

    sf::RectangleShape podloga(sf::Vector2f(szerokoscOkna - 2.f * gruboscSciany, wysokoscOkna - 2.f * gruboscSciany));
    podloga.setPosition(gruboscSciany, gruboscSciany);
    podloga.setFillColor(sf::Color(45, 42, 46));

    // wektor przechowujacy 4 zewnetrzne sciany pokoju
    std::vector<Sciana> sciany;
    sciany.push_back(Sciana(0.f, 0.f, szerokoscOkna, gruboscSciany));
    sciany.push_back(Sciana(0.f, wysokoscOkna - gruboscSciany, szerokoscOkna, gruboscSciany));
    sciany.push_back(Sciana(0.f, 0.f, gruboscSciany, wysokoscOkna));
    sciany.push_back(Sciana(szerokoscOkna - gruboscSciany, 0.f, gruboscSciany, wysokoscOkna));

    Postac gracz(szerokoscOkna / 2.f, wysokoscOkna / 2.f);
    
    // wektor na wszystkie aktualnie lecace pociski
    std::vector<Pocisk> pociski;


    // wektor przeciwnikow w pokoju
    std::vector<Przeciwnik> przeciwnicy;

    // bezpieczne punkty spawnu przy krawedziach pokoju
    std::vector<sf::Vector2f> punktySpawnu = 
    {
        {130.f, 130.f},
        {szerokoscOkna - 130.f, 130.f},
        {130.f, wysokoscOkna - 130.f},
        {szerokoscOkna - 130.f, wysokoscOkna - 130.f},
        {szerokoscOkna / 2.f, 120.f},
        {szerokoscOkna / 2.f, wysokoscOkna - 120.f}
    };

    // pierwsza fala na start gry
    przeciwnicy.push_back(Przeciwnik(130.f, 130.f, 130.f, 3));
    przeciwnicy.push_back(Przeciwnik(szerokoscOkna - 130.f, 130.f, 130.f, 3));

    int wynik = 0;                 // liczba pokonanych przeciwnikow
    float odstepSpawnu = 2.4f;     // co ile sekund pojawia sie nowy przeciwnik
    float licznikSpawnu = odstepSpawnu;
    const float minimalnaOdlegloscOdGracza = 180.f;
    
    // zegar do mierzenia czasu trwania pojedynczej klatki (dt)
    sf::Clock zegar;

    while (window.isOpen()) 
    {
        float dt = zegar.restart().asSeconds();

        sf:: Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }
        }

        // aktualizacja logiki gracza (ruch + tworzenie pociskow)
        gracz.aktualizuj(dt, sciany, pociski);

        // spawner przeciwnikow co okreslony czas
        licznikSpawnu -= dt;
        if (licznikSpawnu <= 0.f)
        {
            int indeksSpawnu = std::rand() % punktySpawnu.size();
            sf::Vector2f wybranyPunkt = punktySpawnu[indeksSpawnu];

            // szukamy punktu wystarczajaco daleko od graczau
            for (int i = 0; i < punktySpawnu.size(); i++)
            {
                sf::Vector2f kandydat = punktySpawnu[(indeksSpawnu + i) % punktySpawnu.size()];
                float dx = kandydat.x - gracz.pobierzPozycje().x;
                float dy = kandydat.y - gracz.pobierzPozycje().y;
                float dystans = std::sqrt(dx * dx + dy * dy);

                wybranyPunkt = kandydat;
                if (dystans >= minimalnaOdlegloscOdGracza)
                {
                    break;
                }
            }

            
            float szybkoscWroga = 130.f;
            int zycieWroga = 3;

            // co kilka pokonanych wrogow pojawia sie silniejszy/szybszy przeciwnik
            bool mocniejszy = (wynik > 0 && wynik % 5 == 0);
            if (mocniejszy)
            {
                szybkoscWroga = 165.f;
                zycieWroga = 5;
            }

            przeciwnicy.push_back(Przeciwnik(wybranyPunkt.x, wybranyPunkt.y, szybkoscWroga, zycieWroga));

            // Lekkie przyspieszenie spawnu wraz ze wzrostem wyniku (min. 0.9s)
            odstepSpawnu = 2.4f - (wynik * 0.05f);
            if (odstepSpawnu < 0.9f) odstepSpawnu = 0.9f;
            licznikSpawnu = odstepSpawnu;
        }

        // aktualizacja wszystkich pociskow i sprawdzanie kolizji ze scianami
        for (int i = 0; i < pociski.size(); ) // nie ma tu i++ na koncu, bo po usunieciu elementu wektor sam przesuwa indeksy
        {
            pociski[i].aktualizuj(dt);

            bool trafilSciane = pociski[i].czyTrafiaWSciane(sciany);
            bool trafilWroga = false;

            if (!trafilSciane)
                trafilWroga = pociski[i].czyTrafiaWPrzeciwnika(przeciwnicy);
            if (trafilSciane || trafilWroga)
                pociski.erase(pociski.begin() + i);
            else
                i++; // przechodzimy do kolejnego pocisku
        }

        // aktualizacja przeciwnikow, obrazenia dla gracza, usuwanie i zliczanie pokonanych wrogow
        for (int i = 0; i < przeciwnicy.size(); )
        {
            przeciwnicy[i].aktualizuj(dt, gracz.pobierzPozycje(), sciany);
            przeciwnicy[i].czyTrafiaWGracza(gracz);

            if (!przeciwnicy[i].czyZyje())
            {
                wynik++;
                przeciwnicy.erase(przeciwnicy.begin() + i);
            }
            else 
                i++;
        }

        // tymczasowe zakonczenie gry
        if (!gracz.czyZyje())
            window.close();

        window.setTitle("Escape from the Basement - Etap 3 | HP: " + std::to_string(gracz.pobierzZycie()) + " | Wynik: " + std::to_string(wynik)); // wyswietlanie HP gracza i wyniku
        window.clear(sf::Color(20, 20, 30));
        window.draw(podloga);
        for (int i = 0; i < sciany.size(); i++)
        {
            sciany[i].rysuj(window);
        }
        for (int i = 0; i < pociski.size(); i++)
        {
            pociski[i].rysuj(window);
        }
        for (int i = 0; i < przeciwnicy.size(); i++)
        {
            przeciwnicy[i].rysuj(window);
        }
        gracz.rysuj(window);
        window.display();
    }

    return 0;
}