#include "Stone.h"
// tablica kolorow: numer pozycji = liczba zyc , 0 = przezroczysty, 1 = czerwony, 2 = zolty, 3 = niebieski
const std::array<sf::Color, 4> Stone::m_colorLUT = {
    sf::Color::Transparent,// L = 0
    sf::Color::Red,// L = 1
    sf::Color::Yellow,// L = 2
    sf::Color::Blue// L = 3
};

Stone::Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L)
    : m_punktyZycia(L), m_jestZniszczony(false)// na starcie blok ma L zyc i nie jest zniszczony
{
    this->setPosition(startPos);// metoda odziecziczona po rectangleshape: ustawia miejsce bloku
    this->setSize(rozmiar);// tez odziedzoczona, ustawia wielkosc bloku
    this->setOutlineThickness(2.f);//obwodka grubosci 2px , zeby bloki bylo od siebie widac 
    aktualizujKolor();//ustawia kolor startowy wedlug liczby zyc
}
void Stone::trafienie()
{
    if (m_jestZniszczony)//jesli jest zniszczony, nic nie rob
    {
        return;
    }
    m_punktyZycia--;//odejmuje jedno zycie
    aktualizujKolor();// zmienia kolor na odpowiedni do nowej liczby zyc
    if (m_punktyZycia <= 0)//czy skonczyly sie zycia?
    {
        m_jestZniszczony = true;// blok zniszczony
    }
}

void Stone::aktualizujKolor()
{
    if (m_punktyZycia >= 0 && m_punktyZycia < (int)m_colorLUT.size())//zabezpiecza zeby nie wyjsc poza tablice
    {
        this->setFillColor(m_colorLUT[m_punktyZycia]);//wez kolor z tablicy z numerem = liczba zyc
    }
}
bool Stone::isDestroyed() const
{
    return m_jestZniszczony;
}
int Stone::getHP()const
{
    return m_punktyZycia; //oddaje liczbe zyc
}
void Stone::draw(sf::RenderTarget& target) const
{
    if (!m_jestZniszczony)// zniszczonych blokow nie rysujemy         
    {
        target.draw(*this);//*this = ten blok, rysujemy go jako zwykly prosokat
    }
}