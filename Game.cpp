#include "Game.h"
#include "StanGry.h"
#include <cstdlib>
#include <cmath>

Game::Game()
{
    m_gracz = nullptr;

    m_podloga.setSize(sf::Vector2f(m_szerokoscOkna - 2.f * m_gruboscSciany, m_wysokoscOkna - 2.f * m_gruboscSciany));
    m_podloga.setPosition(m_gruboscSciany, m_gruboscSciany);
    m_podloga.setFillColor(sf::Color(45, 42, 46));

    m_sciany.push_back(Sciana(0.f, 0.f, m_szerokoscOkna, m_gruboscSciany));
    m_sciany.push_back(Sciana(0.f, m_wysokoscOkna - m_gruboscSciany, m_szerokoscOkna, m_gruboscSciany));
    m_sciany.push_back(Sciana(0.f, 0.f, m_gruboscSciany, m_wysokoscOkna));
    m_sciany.push_back(Sciana(m_szerokoscOkna - m_gruboscSciany, 0.f, m_gruboscSciany, m_wysokoscOkna));

    m_punktySpawnu = {
        {130.f, 130.f},
        {m_szerokoscOkna - 130.f, 130.f},
        {130.f, m_wysokoscOkna - 130.f},
        {m_szerokoscOkna - 130.f, m_wysokoscOkna - 130.f},
        {m_szerokoscOkna / 2.f, 120.f},
        {m_szerokoscOkna / 2.f, m_wysokoscOkna - 120.f}
    };

    reset();
}

void Game::reset()
{
    m_gracz = new Postac(m_szerokoscOkna / 2.f, m_wysokoscOkna / 2.f);
    m_pociski.clear();
    m_przeciwnicy.clear();

    // Poczatkowa fala przeciwnikow
    m_przeciwnicy.push_back(Przeciwnik(130.f, 130.f, 130.f, 3));
    m_przeciwnicy.push_back(Przeciwnik(m_szerokoscOkna - 130.f, 130.f, 130.f, 3));

    m_wynik = 0;
    m_odstepSpawnu = 2.4f;
    m_licznikSpawnu = m_odstepSpawnu;
    m_koniecGry = false;
}

void Game::spawnPrzeciwnika()
{
    int indeksSpawnu = std::rand() % m_punktySpawnu.size();
    sf::Vector2f wybranyPunkt = m_punktySpawnu[indeksSpawnu];

    // szukamy punktu wystarczajaco daleko od graczau
    for (int i = 0; i < m_punktySpawnu.size(); i++)
    {
        sf::Vector2f kandydat = m_punktySpawnu[(indeksSpawnu + i) % m_punktySpawnu.size()];
        float dx = kandydat.x - m_gracz->pobierzPozycje().x;
        float dy = kandydat.y - m_gracz->pobierzPozycje().y;
        float dystans = std::sqrt(dx * dx + dy * dy);

        wybranyPunkt = kandydat;
        if (dystans >= m_minimalnaOdlegloscOdGracza)
        {
            break;
        }
    }

    float szybkoscWroga = 130.f;
    int zycieWroga = 3;

    // co kilka pokonanych wrogow pojawia sie silniejszy/szybszy przeciwnik
    bool mocniejszy = (m_wynik > 0 && m_wynik % 5 == 0);
    if (mocniejszy)
    {
        szybkoscWroga = 165.f;
        zycieWroga = 5;
    }

    m_przeciwnicy.push_back(Przeciwnik(wybranyPunkt.x, wybranyPunkt.y, szybkoscWroga, zycieWroga));

    // lekkie przyspieszenie spawnu wraz ze wzrostem wyniku (min. 0.9s)
    m_odstepSpawnu = 2.4f - (m_wynik * 0.05f);
    if (m_odstepSpawnu < 0.9f)
        m_odstepSpawnu = 0.9f;
    m_licznikSpawnu = m_odstepSpawnu;
}

void Game::update(sf::Time dt)
{
    if (m_koniecGry)
        return;

    float sekundy = dt.asSeconds();

    m_gracz->aktualizuj(sekundy, m_sciany, m_pociski);

    m_licznikSpawnu -= sekundy;
    if (m_licznikSpawnu <= 0.f)
    {
        spawnPrzeciwnika();
    }

    // aktualizacja wszystkich pociskow i sprawdzanie kolizji ze scianami
    for (int i = 0; i < m_pociski.size(); )
    {
        m_pociski[i].aktualizuj(sekundy);

        bool trafilSciane = m_pociski[i].czyTrafiaWSciane(m_sciany);
        bool trafilWroga = false;

        if (!trafilSciane)
            trafilWroga = m_pociski[i].czyTrafiaWPrzeciwnika(m_przeciwnicy);
        if (trafilSciane || trafilWroga)
            m_pociski.erase(m_pociski.begin() + i);
        else
            i++; // przechodzimy do kolejnego pocisku
    }

    // aktualizacja przeciwnikow, obrazenia dla gracza, usuwanie i zliczanie pokonanych wrogow
    for (int i = 0; i < m_przeciwnicy.size(); )
    {
        m_przeciwnicy[i].aktualizuj(sekundy, m_gracz->pobierzPozycje(), m_sciany);
        m_przeciwnicy[i].czyTrafiaWGracza(*m_gracz);

        if (!m_przeciwnicy[i].czyZyje())
        {
            m_wynik++;
            m_przeciwnicy.erase(m_przeciwnicy.begin() + i);
        }
        else
        {
            i++;
        }
    }

    if (!m_gracz->czyZyje())
    {
        m_koniecGry = true;
    }
}

void Game::render(sf::RenderTarget& target)
{
    target.draw(m_podloga);

    for (int i = 0; i < m_sciany.size(); i++)
    {
        m_sciany[i].rysuj(target);
    }

    for (int i = 0; i < m_pociski.size(); i++)
    {
        m_pociski[i].rysuj(target);
    }

    for (int i = 0; i < m_przeciwnicy.size(); i++)
    {
        m_przeciwnicy[i].rysuj(target);
    }

    m_gracz->rysuj(target);
}

bool Game::czyKoniecGry() const
{
    return m_koniecGry;
}

int Game::pobierzWynik() const
{
    return m_wynik;
}

int Game::pobierzZycieGracza() const
{
    return m_gracz->pobierzZycie();
}

bool Game::zapiszGre(const std::string& nazwaPliku) const
{
    if (m_gracz == nullptr)
        return false;

    StanGry stan;
    stan.capture(*m_gracz, m_przeciwnicy, m_wynik, m_odstepSpawnu, m_licznikSpawnu);
    return stan.saveToFile(nazwaPliku);
}

bool Game::wczytajGre(const std::string& nazwaPliku)
{
    StanGry stan;
    if (!stan.loadFromFile(nazwaPliku))
        return false;

    if (m_gracz == nullptr)
        m_gracz = new Postac(m_szerokoscOkna / 2.f, m_wysokoscOkna / 2.f);

    stan.apply(*m_gracz, m_przeciwnicy, m_wynik, m_odstepSpawnu, m_licznikSpawnu);
    m_pociski.clear();
    m_koniecGry = false;
    return true;
}