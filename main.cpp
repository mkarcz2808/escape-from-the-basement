#include "Pocisk.h"
#include "Sciana.h"
#include "Postac.h"
#include "Przeciwnik.h"
#include <string>

int main()
{
    const float szerokoscOkna = 1000.f;
    const float wysokoscOkna = 700.f;
    const float gruboscSciany = 50.f;

    sf::RenderWindow window(sf::VideoMode({(unsigned)szerokoscOkna, (unsigned)wysokoscOkna}), "Escape from the Basement - Etap 2");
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
    przeciwnicy.push_back(Przeciwnik(220.f, 180.f, 130.f, 3));
    przeciwnicy.push_back(Przeciwnik(780.f, 180.f, 130.f, 3));
    przeciwnicy.push_back(Przeciwnik(500.f, 150.f, 160.f, 2));
    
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

        // aktualizacja przeciwnikow, obrazenia dla gracza i usuwanie pokonanych wrogow
        for (int i = 0; i < przeciwnicy.size(); )
        {
            przeciwnicy[i].aktualizuj(dt, gracz.pobierzPozycje(), sciany);
            przeciwnicy[i].czyTrafiaWGracza(gracz);

            if (!przeciwnicy[i].czyZyje())
                przeciwnicy.erase(przeciwnicy.begin() + i);
            else 
                i++;
        }

        // tymczasowe zakonczenie gry
        if (!gracz.czyZyje())
            window.close();

        window.setTitle("Escape from the Basement - Etap 2 | HP: " + std::to_string(gracz.pobierzZycie())); // wyswietlanie HP gracza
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