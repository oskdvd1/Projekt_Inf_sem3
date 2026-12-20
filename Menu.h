#pragma once                         
#include <SFML/Graphics.hpp>         
#include <vector>         
#define MAX_LICZBA_POZIOMOW 3 //ile pozycji ma menu

class Menu
{
private:
    sf::Font font;     
    std::vector<sf::Text> menu;//lista napisow menu
    int selectedItem = 0; 

public:
    Menu(float width, float height);//konstruktor, wczytuje czcionke i ustawia napisy
    ~Menu() {}; // destruktor - pusty, nic nie sprzata
    void przesunG(); //przesuwa zaznaczenie do gory
    void przesunD(); //przesuwa zaznaczenie w dol
    int getSelectedItem() { return selectedItem; }//ktora pozycja jest aktualnie zaznaczona 
    void draw(sf::RenderWindow& window);//rysuje menu w oknie
};