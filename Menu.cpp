#include "Menu.h"
#include <iostream>  

Menu::Menu(float width, float height)
{
    if (!font.openFromFile("arial.ttf"))//sproboj wczytac czcionke z pliku
    {
        std::cout << "Nie moge wczytac arial.ttf, wrzuc go do folderu projektu\n";
        return; // bez czcionki zostawia menu puste
    }
    sf::Text t(font);// w SFML 3 napis musi od razu dostac czcionke
    t.setFillColor(sf::Color::Cyan);// pierwsza pozycja jest zaznaczona kolorem
    t.setString("Nowa gra");
    t.setPosition(sf::Vector2f(width / 3, height / (MAX_LICZBA_POZIOMOW + 1) * 1));
    menu.push_back(t);//dodaje napis do listy
    t.setFillColor(sf::Color::White);// reszta jest biala
    t.setString("Wczytaj gre");
    t.setPosition(sf::Vector2f(width / 3, height / (MAX_LICZBA_POZIOMOW + 1) * 2));
    menu.push_back(t);
    t.setFillColor(sf::Color::White);
    t.setString("Ostatnie wyniki");  
    t.setPosition(sf::Vector2f(width / 3, height / (MAX_LICZBA_POZIOMOW + 1) * 3));
    menu.push_back(t);
    t.setFillColor(sf::Color::White);
    t.setString("Wyjscie"); 
    t.setPosition(sf::Vector2f(width / 3, height / (MAX_LICZBA_POZIOMOW + 1) * 4));
    menu.push_back(t);
}
void Menu::draw(sf::RenderWindow& window)
{
    if (menu.empty())//brak czcionki = brak napisow = nie rysuje
    {
        return;
    }
    for (int i = 0; i < MAX_LICZBA_POZIOMOW; i++) 
    {
        window.draw(menu[i]);
    }
}
void Menu::przesunG()
{
    if (menu.empty())
    {
        return;
    }
    if (selectedItem >= 0 && selectedItem < MAX_LICZBA_POZIOMOW)
    {
        menu[selectedItem].setFillColor(sf::Color::White);// stara pozycja wraca do bialego
        menu[selectedItem].setStyle(sf::Text::Regular);
        selectedItem--; // idzie w gore
        if (selectedItem < 0)// czy wyszlismy nad pierwsza?
            selectedItem = MAX_LICZBA_POZIOMOW - 1;// to przejdz na ostatnia
        menu[selectedItem].setFillColor(sf::Color::Cyan);// nowa pozycja na kolor i pogrubiona
        menu[selectedItem].setStyle(sf::Text::Bold);
    }
}
void Menu::przesunD()
{
    if (menu.empty())
    {
        return;
    }
    if (selectedItem >= 0 && selectedItem < MAX_LICZBA_POZIOMOW)
    {
        menu[selectedItem].setFillColor(sf::Color::White);
        menu[selectedItem].setStyle(sf::Text::Regular);
        selectedItem++; // idzie w dol
        if (selectedItem >= MAX_LICZBA_POZIOMOW) // czy wyszlismy pod ostatnia?
            selectedItem = 0;// to przejdz na pierwsza
        menu[selectedItem].setFillColor(sf::Color::Cyan);
        menu[selectedItem].setStyle(sf::Text::Bold);
    }
}