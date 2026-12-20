#include "Pilka.h"
#include <cmath> //potrzebne do wartosci bezwzglednej
#include <algorithm> //potrzebne do std::min i max
Pilka::Pilka(float x_in, float y_in, float vx_in, float vy_in, float radius_in) : x(x_in), y(y_in), vx(vx_in), vy(vy_in), radius(radius_in)  //wpisuje wartosci do pol
{
    shape.setRadius(radius);// rozmiar kola
    shape.setOrigin({radius, radius});// punkt odniesienia na srodek kola
    shape.setPosition({x, y});// ustawia kolo w oknie
    shape.setFillColor(sf::Color::White);// kolor pilki bialy
}

void Pilka::move()
{
    x += vx; //przesuwa w poziomie o predkosc
    y += vy;// przesuwa w pionie o predkosc
    shape.setPosition({x, y});// kolo dostaje nowa pozycje
}

void Pilka::bounceX()
{
    vx = -vx;// odwraca znak, leciala w prawo to nagle w lewo i odwrotnie
}

void Pilka::bounceY()
{
    vy = -vy;// odwraca znak, leciala w dol , leci w gore i odwrotnie
}
void Pilka::collideWalls(float width, float height)
{
    if (x - radius <= 0.f) // czy lewy brzeg pilki dotknal lewej sciany?
    {
        x = radius;// wyciaga pilke ze sciany
        bounceX();// odbija
    }
    if (x + radius >= width)// czy prawy brzeg pilki dotknal prawej sciany
    {
        x = width - radius;// wyciaga pilke ze sciany
        bounceX();// odbija
    }
    if (y - radius <= 0.f) // czy gorny brzeg pilki dotknal sufitu?
    {
        y = radius;//wyciaga pilke z sufitu
        bounceY();// odbija
    }
    //na dole nie odbijam, jak pilka spadnie to przegrana
    shape.setPosition({x, y});// zapisuje poprawiona pozycje 
}
bool Pilka::collidePaddle(const Paletka& p)
{
    float gora = p.getY() - p.getWysokosc() / 2.f;// y gornej krawedz paletki
    float lewo = p.getX() - p.getSzerokosc() / 2.f;// x lewego konca paletki
    float prawo = p.getX() + p.getSzerokosc() / 2.f;// x prawego konca paletki
    bool poziomo = (x >= lewo) && (x <= prawo); //pilka jest nad paletka
    bool pionowo = (y + radius >= gora) && (y - radius < gora);//dol pilki dotnal gory paletki , a przyleciala od gory

    if (poziomo && pionowo)// oba warunki naraz = trafienie
    {
        vy = -std::abs(vy);// po odbiciu pilka leci w gore
        y = gora - radius; //kladzie pilke nad paletka by sie nie skleily
        shape.setPosition({x, y});
        return true; // trafila
    }
    return false; //nie trafila
}
bool Pilka::collideStone(const Stone& s)
{
    if (s.isDestroyed()) // zniszczony blok nie istnieje dla pilki
    {
        return false;
    }
    float lewo = s.getPosition().x; // lewa krawedz bloku          
    float gora = s.getPosition().y;//gorna krawedz bloku
    float prawo = lewo + s.getSize().x;// prawa krawedz bloku
    float dol = gora + s.getSize().y;// dolna krawedz bloku
    //punkt bloku najblizszy srodkowi pilki
    float najblizszyX = std::max(lewo, std::min(x, prawo));
    float najblizszyY = std::max(gora, std::min(y, dol));
    float dx = x - najblizszyX;// odleglosc srodka pilki od tego punktu w poziomie
    float dy = y - najblizszyY;// oraz w pionie
    if (dx * dx + dy * dy > radius * radius)// odleglosc wieksza niz promien , czyli pilka nie dotyka
    {
        return false;
    }
    if (std::abs(dx) > std::abs(dy))// pilka jest bardziej z boku niz z gory/dolu
    {
        if (vx > 0.f)// leciala w prawo, czyli uderzyla w lewy bok bloku
        {
            x = lewo - radius;//wypycha ja na lewo od bloku
        }
        else// leciala w lewo czyli uderzyla w prawy bok bloku
        {
            x = prawo + radius;//wypycha ja na prawo od bloku
        }
        bounceX();//odbija poziomo
    }
    else// pilka uderzyla w gore lub dol bloku
    {
        if (vy > 0.f)// leciala w dol, czyli uderzyla w gore bloku
        {
            y = gora - radius;// wypycha ja nad blok
        }
        else// leciala w gore czyli uderzyla w spod bloku
        {
            y = dol + radius;// wypycha ja pod blok
        }
        bounceY();// odbija pionowo
    }
    shape.setPosition({x, y});
    return true; //trafila w blok
}
void Pilka::reset(sf::Vector2f pos, sf::Vector2f vel)
{
    x = pos.x; //nowa pozycja i nowa predkosc
    y = pos.y;
    vx = vel.x;
    vy = vel.y;
    shape.setPosition({x,y}); //pilka tez musi sie przestawic
}
void Pilka::draw(sf::RenderTarget& target)
{
    target.draw(shape);// narysuj kolo w oknie
}

float Pilka::getX() const
{
    return x;
}

float Pilka::getY() const
{
    return y;
}

float Pilka::getVx() const
{
    return vx;
}

float Pilka::getVy() const
{
    return vy;
}

float Pilka::getRadius() const
{
    return radius;
}