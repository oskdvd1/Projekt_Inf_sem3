#pragma once                         
#include <SFML/Graphics.hpp>        
#include <vector>                    

class Wyniki
{
private:
    sf::Font font;// czcionka do rysowania napisow
    bool m_fontOk = false;// czy czcionka sie wczytala
    std::vector<int> m_lista;// wszystkie wyniki, od najstarszego do najnowszego

public:
    Wyniki();// wczytuje czcionke i stare wyniki z pliku wyniki.txt
    void dodaj(int punkty);// dopisuje nowy wynik do listy i do pliku
    void draw(sf::RenderWindow& window);// rysuje ekran "Ostatnie wyniki"
};