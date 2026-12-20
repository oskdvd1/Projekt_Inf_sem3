#include <SFML/Graphics.hpp>         
#include <iostream>                 
#include "Game.h"                    
#include "Menu.h"   
#include "Wyniki.h"                 
// stany programu: w ktorym jestesmy miejscu
enum class AppState { Menu, Playing, Scores, Exiting };

int main()
{
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");   
    window.setFramerateLimit(60); //60fps
    window.setKeyRepeatEnabled(false);// trzymany klawisz daje jedno zdarzenie, nie serie
    Menu menu(window.getSize().x, window.getSize().y); // menu dostaje rozmiar okna
    Game game; // gra: tworzy paletke, pilke i bloki
    Wyniki wyniki;
    AppState currentState = AppState::Menu;// zaczynamy w menu
    sf::Clock zegar;// zegar do zliczania dt
    while (window.isOpen())// petla glowna programu
    {
        sf::Time dt = zegar.restart();// ile czasu minelo od poprzedniej klatki
        while (const std::optional event = window.pollEvent())// zdarzenia
        {
            if (event->is<sf::Event::Closed>())// klikniecie krzyzyka
                window.close();
            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())//czy nacisnieto klawisz
            {
                if (currentState == AppState::Menu)// jestesmy w menu
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up)
                        menu.przesunG();// strzalka w gore
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Down)
                        menu.przesunD();// strzalka w dol
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter)// enter wybiera pozycje
                    {
                        if (menu.getSelectedItem() == 0) //nowa gra
                        {
                            game = Game(); //swieza gra od zera
                            currentState = AppState::Playing;//zmiana stanu
                        }
                        else if (menu.getSelectedItem() == 1) //wczytaj gre
                        {
                            if (game.loadGame()) //czy udalo sie wczytac?
                            {
                                currentState = AppState::Playing;
                            }
                        }                                       
                        else if (menu.getSelectedItem() == 2) //ostatnie wyniki
                        {
                            currentState = AppState::Scores; // pokazuje ekran wynikow
                        }
                        else if (menu.getSelectedItem() == 3) //wyjscie
                        {
                            currentState = AppState::Exiting;
                        } 
                    }
                }
                else if (currentState == AppState::Playing)// jestesmy w grze
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                        currentState = AppState::Menu;// ESC wraca do menu
                    if (keyPressed->scancode == sf::Keyboard::Scancode::F5)
                        game.saveGame(); //f5 zapisuje gre
                }
                else if (currentState == AppState::Scores)// jestesmy na ekranie wynikow
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    currentState = AppState::Menu; //ESC wraca do menu
                }
            }
        }
        if (currentState == AppState::Playing)// logika gry tylko w stanie Playing
        {
            game.update(dt);
            if (game.isOver())//czy pilka spadla?
            {
                wyniki.dodaj(game.getScore());
                currentState = AppState::Menu;// to wracamy do menu
            }
        }
        if (currentState == AppState::Exiting)// wybrano wyjscie
            window.close();
        window.clear();// czysci okno
        if (currentState == AppState::Menu)
            menu.draw(window);//rysuje menu
        else if (currentState == AppState::Playing)
            game.render(window);//rysuje gre
        else if (currentState == AppState::Scores)
            wyniki.draw(window); // na ekranie wynikow rysuje liste
        window.display(); // pokaz gotowy obraz
    }

    return 0;
}