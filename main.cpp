#include <SFML/Graphics.hpp>         
#include <iostream>                 
#include "Game.h"                    
#include "Menu.h"                    
// stany programu: w ktorym jestesmy miejscu
enum class GameState { Menu, Playing, Scores, Exiting };

int main()
{
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");   
    window.setFramerateLimit(60); //60fps
    window.setKeyRepeatEnabled(false);// trzymany klawisz daje jedno zdarzenie, nie serie
    Menu menu(window.getSize().x, window.getSize().y); // menu dostaje rozmiar okna
    Game game; // gra: tworzy paletke, pilke i bloki
    GameState currentState = GameState::Menu;// zaczynamy w menu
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
                if (currentState == GameState::Menu)// jestesmy w menu
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up)
                        menu.przesunG();// strzalka w gore
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Down)
                        menu.przesunD();// strzalka w dol
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter)// enter wybiera pozycje
                    {
                        if (menu.getSelectedItem() == 0)// nowa gra
                        {
                            game = Game();// swieza gra od zera
                            currentState = GameState::Playing;// zmiana stanu
                        }
                        else if (menu.getSelectedItem() == 1)// Ostatnie wyniki
                        {
                            std::cout << "Ostatnie wyniki... (jeszcze ich nie ma)\n";
                        }
                        else if (menu.getSelectedItem() == 2)// Wyjscie
                        {
                            currentState = GameState::Exiting;
                        }
                    }
                }
                else if (currentState == GameState::Playing)// jestesmy w grze
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                        currentState = GameState::Menu;// ESC wraca do menu
                }
            }
        }
        if (currentState == GameState::Playing)// logika gry tylko w stanie Playing
        {
            game.update(dt);
            if (game.isOver())//czy pilka spadla?
                currentState = GameState::Menu;// to wracamy do menu
        }
        if (currentState == GameState::Exiting)// wybrano wyjscia
            window.close();
        window.clear();// czysci okno
        if (currentState == GameState::Menu)
            menu.draw(window);//rysuje menu
        else if (currentState == GameState::Playing)
            game.render(window);//rysuje gre
        window.display(); // pokaz gotowy obraz
    }

    return 0;
}