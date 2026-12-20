#pragma once // wkleja plik tylko raz
#include <SFML/Graphics.hpp> //biblioteka sfml

class Paletka //przepis na paletke z ktorej robie potem obiekty
{
private: //ukryte przed reszta programu
    float x; //srodek paletki poziom
    float y; //srodek paletki pion
    float szerokosc; //dlugosc paletki w pikselach
    float wysokosc; //grubosc paletki w pikselach
    float predkosc; // o ile pikseli paletka przesuwa sie w jednej klatce
    sf::RectangleShape shape; //prostokat z sfml, z niego rysuje paletke
public: // zewnetrzne pliki moga korzystac z tego
    Paletka(float x_in, float y_in, float szer_in, float wys_in, float pred_in); // konstruktor ktory uruchamia sie przy tworzeniu paletki
    void moveLeft(); //przesun paletke w lewo
    void moveRight(); //przesun paletke w prawo
    void clampToBounds(float width); // nie pozwala paletce wyjsc poza ekran
    void setPosition(sf::Vector2f pos); //ustawia paletke w podanym miejscu(przydatne do wczytywania gry)
    void draw(sf::RenderTarget& target); // narysuj paletke w oknie 
    float getX() const; //gettery pozwalaja odczytac wartosc ale jej nie zmieniaja, const powoduje ze ta metoda nic nie zmienia w obiekcie
    float getY() const; 
    float getSzerokosc() const;
    float getWysokosc() const;
};