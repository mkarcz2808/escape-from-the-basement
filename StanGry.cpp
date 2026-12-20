#include "StanGry.h"
#include <fstream>

void StanGry::capture(const Postac& gracz, const std::vector<Przeciwnik>& przeciwnicy, int wynik, float odstepSpawnu, float licznikSpawnu)
{
    m_pozycjaGracza = gracz.pobierzPozycje();
    m_zycieGracza = gracz.pobierzZycie();
    m_wynik = wynik;
    m_odstepSpawnu = odstepSpawnu;
    m_licznikSpawnu = licznikSpawnu;

    m_przeciwnicy.clear();
    for (int i = 0; i < przeciwnicy.size(); i++)
    {
        sf::Vector2f pos = przeciwnicy[i].pobierzPozycje();
        PrzeciwnikData dane;
        dane.x = pos.x;
        dane.y = pos.y;
        dane.szybkosc = przeciwnicy[i].pobierzSzybkosc();
        dane.hp = przeciwnicy[i].pobierzZycie();
        m_przeciwnicy.push_back(dane);
    }
}

bool StanGry::saveToFile(const std::string& filename) const
{
    std::ofstream file(filename);
    if (!file.is_open())
        return false;

    file << "PLAYER " << m_pozycjaGracza.x << " " << m_pozycjaGracza.y << " " << m_zycieGracza << "\n";
    file << "SCORE " << m_wynik << " " << m_odstepSpawnu << " " << m_licznikSpawnu << "\n";
    file << "ENEMIES_COUNT " << m_przeciwnicy.size() << "\n";

    for (int i = 0; i < m_przeciwnicy.size(); i++)
    {
        file << m_przeciwnicy[i].x << " "
             << m_przeciwnicy[i].y << " "
             << m_przeciwnicy[i].szybkosc << " "
             << m_przeciwnicy[i].hp << "\n";
    }

    file.close();
    return true;
}

bool StanGry::loadFromFile(const std::string& filename)
{
    std::ifstream file(filename);
    if (!file.is_open())
        return false;

    std::string label;

    if (!(file >> label >> m_pozycjaGracza.x >> m_pozycjaGracza.y >> m_zycieGracza) || label != "PLAYER")
        return false;

    if (!(file >> label >> m_wynik >> m_odstepSpawnu >> m_licznikSpawnu) || label != "SCORE")
        return false;

    int liczbaPrzeciwnikow = 0;
    if (!(file >> label >> liczbaPrzeciwnikow) || label != "ENEMIES_COUNT" || liczbaPrzeciwnikow < 0)
        return false;

    m_przeciwnicy.clear();
    for (int i = 0; i < liczbaPrzeciwnikow; i++)
    {
        PrzeciwnikData dane;
        if (!(file >> dane.x >> dane.y >> dane.szybkosc >> dane.hp))
            return false;
        m_przeciwnicy.push_back(dane);
    }

    file.close();
    return true;
}

void StanGry::apply(Postac& gracz, std::vector<Przeciwnik>& przeciwnicy, int& wynik, float& odstepSpawnu, float& licznikSpawnu)
{
    gracz.ustawPozycje(m_pozycjaGracza);
    gracz.ustawZycie(m_zycieGracza);

    wynik = m_wynik;
    odstepSpawnu = m_odstepSpawnu;
    licznikSpawnu = m_licznikSpawnu;

    przeciwnicy.clear();
    for (int i = 0; i < m_przeciwnicy.size(); i++)
    {
        przeciwnicy.push_back(Przeciwnik(m_przeciwnicy[i].x, m_przeciwnicy[i].y, m_przeciwnicy[i].szybkosc, m_przeciwnicy[i].hp));
    }
}