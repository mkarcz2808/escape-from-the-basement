#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
#include <vector>
#include "Game.h"
#include "Menu.h"

enum class GameState
{
    Menu,
    Playing,
    Scores,
    Exiting
};

int main()
{
    std::srand(std::time(NULL));

    sf::RenderWindow window(sf::VideoMode(1000, 700), "Escape from the Basement - Menu");
    window.setFramerateLimit(60);

    Menu menu(static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y));
    Game game;
    GameState currentState = GameState::Menu;

    std::vector<int> ostatnieWyniki;
    sf::Font fontWynikow;
    bool zaladowanoCzcionke = fontWynikow.loadFromFile("arial.ttf");
    
    sf::Text tekstWynikow;
    if (zaladowanoCzcionke)
    {
        tekstWynikow.setFont(fontWynikow);
        tekstWynikow.setCharacterSize(30);
        tekstWynikow.setFillColor(sf::Color::White);
        tekstWynikow.setPosition(300.f, 150.f);
    }

    // zegar do mierzenia czasu trwania pojedynczej klatki (dt)
    sf::Clock zegar;

    while (window.isOpen()) 
    {
        sf::Time dt = zegar.restart();

        sf:: Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }
        

            if (event.type == sf::Event::KeyPressed)
            {
                switch (currentState)
                {
                case GameState::Menu:
                    if (event.key.code == sf::Keyboard::Up)
                    {
                        menu.przesunG();
                    }
                    else if (event.key.code == sf::Keyboard::Down)
                    {
                        menu.przesunD();
                    }
                    else if (event.key.code == sf::Keyboard::Enter)
                    {
                        if (menu.getSelectedItem() == 0)
                        {
                            game.reset();
                            currentState = GameState::Playing;
                        }
                         else if (menu.getSelectedItem() == 1)
                        {
                            if (game.wczytajGre("zapis.txt"))
                            {
                                std::cout << "Gra wczytana!\n";
                                currentState = GameState::Playing;
                            }
                            else
                            {
                                std::cout << "Blad: brak pliku zapis.txt lub nieprawidlowy format.\n";
                            }
                        }
                        else if (menu.getSelectedItem() == 2)
                        {
                            currentState = GameState::Scores;
                            window.setTitle("Escape from the Basement - Ostatnie wyniki");
                        }
                        else if (menu.getSelectedItem() == 3)
                        {
                            currentState = GameState::Exiting;
                        }
                    }
                    break;
                    
                case GameState::Playing:
                    if (event.key.code == sf::Keyboard::Escape)
                    {
                        currentState = GameState::Menu;
                        window.setTitle("Escape from the Basement - Menu");
                    }
                    else if (event.key.code == sf::Keyboard::F5)
                    {
                        if (game.zapiszGre("zapis.txt"))
                            std::cout << "Gra zapisana!\n";
                        else
                            std::cout << "Blad: nie udalo sie zapisac gry.\n";
                    }
                    break;

                case GameState::Scores:
                    if (event.key.code == sf::Keyboard::Escape || event.key.code == sf::Keyboard::Enter)
                    {
                        currentState = GameState::Menu;
                        window.setTitle("Escape from the Basement - Menu");
                    }
                    break;

                default:
                    break;
            
                }
            }
        }

        if (currentState == GameState::Exiting)
        {
            window.close();
            continue;
        }

        // logika aktualizacji tylko w stanie Playing
        if (currentState == GameState::Playing)
        {
            game.update(dt);
            window.setTitle("Escape from the Basement | HP: " + std::to_string(game.pobierzZycieGracza()) + " | Wynik: " + std::to_string(game.pobierzWynik()));
        
            if (game.czyKoniecGry())
            {
                int wynikKoncowy = game.pobierzWynik();
                std::cout << "Koniec gry! Wynik: " << wynikKoncowy << "\n";

                ostatnieWyniki.insert(ostatnieWyniki.begin(), wynikKoncowy);
                if (ostatnieWyniki.size() > 5)
                    ostatnieWyniki.pop_back();

                currentState = GameState::Scores;
                window.setTitle("Escape from the Basement - Ostatnie wyniki");
            }
        }
        
        // renderowanie wybranego stanu
        window.clear(sf::Color(20, 20, 30));

        if (currentState == GameState::Menu)
        {
            menu.draw(window);
        }
        else if (currentState == GameState::Playing)
        {
            game.render(window);
        }
        else if (currentState == GameState::Scores && zaladowanoCzcionke)
        {
            std::string tresc = "Ostatnie wyniki:\n\n";
            if (ostatnieWyniki.empty())
            {
                tresc += "Brak zapisanych wynikow.\n";
            }
            else
            {
                for (int i = 0; i < (ostatnieWyniki.size()); i++)
                {
                    tresc += std::to_string(i + 1) + ". " + std::to_string(ostatnieWyniki[i]) + " pokonanych\n";
                }
            }
            tresc += "\n[ESC / ENTER] - Powrot do menu";
            tekstWynikow.setString(tresc);
            window.draw(tekstWynikow);
        }

        window.display();
    }
    
    return 0;
}