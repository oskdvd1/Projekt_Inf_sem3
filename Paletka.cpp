#include "Paletka.h" // dolaczam opis klasy zeby kompilator wiedzial co zbudowac 
// konstruktor po dwukropku tworzy nowy obiekt klasy paletka i od razu przypisje poczatkowe parametry 
Paletka::Paletka(float x_in, float y_in, float szer_in, float wys_in, float pred_in) : x(x_in), y(y_in), szerokosc(szer_in), wysokosc(wys_in), predkosc(pred_in)
{
    shape.setSize({szerokosc, wysokosc}); // rozmiar prostokata
    shape.setOrigin({szerokosc / 2.f, wysokosc / 2.f}); // punkt odniesienia na srodek zeby (x,y) bylo srodkiem paletki
    shape.setPosition({x, y});// ustawia prostokat w oknie
    shape.setFillColor(sf::Color::Green); //kolor paletki
}
void Paletka::moveLeft()
{
    x -= predkosc;// zmniejszam x, ide w lewo
    shape.setPosition({x, y});//prostokat dostaje nowa pozycje zeby nie zostac w starym miejscu
}
void Paletka::moveRight()
{
    x += predkosc;// zwiekszam x, ide w prawo
    shape.setPosition({x, y});
}

void Paletka::clampToBounds(float width)
{
    if (x - szerokosc / 2.f < 0.f) //czy lewy brzeg paletki wyszedl za ekran?
    {
        x = szerokosc / 2.f;// jesli tak to ustaw ja przy lewej krawedzi
    }
    if (x + szerokosc / 2.f > width)// czy prawy brzeg paletki wyszedl za ekran?
    {
        x = width - szerokosc / 2.f; // jesli tak to ustaw ja prz prawej krawedzi
    }
    shape.setPosition({x, y});//zapisuje poprawiona pozycje w prostokacie 
}
void Paletka::setPosition(sf::Vector2f pos)
{
    x = pos.x;//zapamietuje nowe wspolrzedne
    y = pos.y;
    shape.setPosition({x,y}); //przestawia prostokat w oknie
}
void Paletka::draw(sf::RenderTarget& target)
{
    target.draw(shape);// narysuj prostokat w oknie (target to okno)
}

float Paletka::getX() const
{
    return x;
}

float Paletka::getY() const
{
    return y;
}

float Paletka::getSzerokosc() const
{
    return szerokosc;
}

float Paletka::getWysokosc() const
{
    return wysokosc;
}