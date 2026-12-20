#pragma once                         
#include <SFML/Graphics.hpp>        
#include <vector>               
#include "Paletka.h" 
#include "Pilka.h"
#include "Stone.h"

class Game
{
private:
    Paletka m_paletka;// paletka gracza
    Pilka m_pilka;// pilka
    std::vector<Stone> m_bloki;// wszystkie bloki, ktore jeszcze zyja
    bool m_koniec;// true, gdy pilka spadla - przegrana
public:
    Game();// konstruktor: tworzy paletke, pilke i plansze z blokow
    void update(sf::Time dt);// jedna klatka logiki: ruch, kolizje, usuwanie blokow
    void render(sf::RenderTarget& target);// narysuj wszystko (bez clear i display)
    bool isOver() const;  // czy gra sie skonczyla (pilka spadla)?
};