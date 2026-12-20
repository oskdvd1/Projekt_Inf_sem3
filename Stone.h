#pragma once
#include <SFML/Graphics.hpp>      
#include <array>        

class Stone : public sf::RectangleShape //stone dziedziczy po rectangleshape, blok jest prostokatem wiec dostaje setposition,size,color itd
{
private:
    int m_punktyZycia; //ile jeszcze trafien wytrzyma blok
    bool m_jestZniszczony; //true gdy blok jest zniszczony
    static const std::array<sf::Color, 4> m_colorLUT;// static = jedna wspolna tablica kolorow dla wszystkich blokow
public:
    Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L);// konstruktor: pozycja, rozmiar i liczba zyc
    void trafienie();// pilka trafila w blok, zabierz 1 zycie
    void aktualizujKolor();// ustawia kolor w zaleznosci od liczby zyc
    bool isDestroyed() const;// czy blok jest zniszczony?
    int getHP() const; //ile zyc a blok(do zapisu stanu gry)
    void draw(sf::RenderTarget& target) const;//narysuj blok tylko jesli nie jest zniszczony
};