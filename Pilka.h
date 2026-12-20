#pragma once                         
#include <SFML/Graphics.hpp>       
#include "Paletka.h"// dodaje paletke bo pilka musi znac ten plik by sprawdzac kolizje
#include "Stone.h"//pilka musi znac blok zeby sprawdzac kolizje
class Pilka
{
private:
    float x, y;// srodek pilki
    float vx, vy;// predkosc, o ie pilka przesuwa sie w poziomie i pionie w jednej klatce 
    float radius;// promien pilki
    sf::CircleShape shape;// kolo z sfml ktorym rysuje pilke
public:
    Pilka(float x_in, float y_in, float vx_in, float vy_in, float radius_in);  // konstruktor
    void move();// przesuwa pilke o jej predkosc
    void bounceX();//odbija w poziomie (zmienia kierunek vx)
    void bounceY();//odbija w pionie (zmiana kierunku vy)
    void collideWalls(float width, float height); //odbija od lewej i prawej sciany i sufitu
    bool collidePaddle(const Paletka& p);// sprawdza kolizje z paletka, daje true jesli trafila
    bool collideStone(const Stone& s); //kolizja z blokiem, zwraca true jesli trafila
    void reset(sf::Vector2f pos, sf::Vector2f vel); //ustawia pilke w miejscu pos i nadaje jej predkosc vel(wczytywanie gry)
    void draw(sf::RenderTarget& target);//rysuje pilke 
    float getX() const;// gettery do odczytu (potrzebne do main i kolizji)
    float getY() const;
    float getVx() const;
    float getVy() const;
    float getRadius() const;
};