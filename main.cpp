#include <SFML/Graphics.hpp> 
#include <iostream> 
#include "Paletka.h" 
#include "Pilka.h"

int main()
{
    const float WIDTH = 640.f;// szerokosc okna
    const float HEIGHT = 480.f;//wysokosc okna
    //tworze okno z tytulem, rozmiar podaje w klamrach {}
    sf::RenderWindow window(sf::VideoMode({(unsigned)WIDTH, (unsigned)HEIGHT}), "Arkanoid test");
    window.setFramerateLimit(60);// maksymalnie 60 klatek na sekunde, wiec petla kreci sie 60 razy na sekunde
    Paletka pal(320.f, 440.f, 100.f, 20.f, 8.f);// paletka: x,y, szerokosc, wysokosc, predkosc
    Pilka pilka(320.f, 200.f, 4.f, 3.f, 8.f); //pilka: x,y,vx,vy, promien
    int klatka = 0; //licznik klatek zeby nie wypisywac w konsoli co klatke
    while (window.isOpen()) // petla glowna, jeden obot, jedna klatka gry
    {
        while (const std::optional event = window.pollEvent()) //obsluga zdarzen, bierz po kolei co sie wydarzylo
        {
            if (event->is<sf::Event::Closed>()) // kliknieto krzyzyk?
                window.close();// zamknij okno
        }
        // sterowanie, a lub strzalka w lewo
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
        {
            pal.moveLeft();
        }
        // sterowanie, d lub strzalka w prawo
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
        {
            pal.moveRight();
        }
        pal.clampToBounds(WIDTH);// paletka nie moze wyjsc poza okno
        pilka.move();// pilka robi krok
        float vxPrzed = pilka.getVx();// zapamietuje krok przed odbiciem
        float vyPrzed = pilka.getVy();
        pilka.collideWalls(WIDTH, HEIGHT);// odbija od scian i sufitu
        if (pilka.getVx() != vxPrzed) //jak sie zmienilo vx, to odbija od sutitu
        {
            std::cout << "ODBICIE OD SCIANY BOCZNEJ\n";
        }
        if (pilka.getVy() != vyPrzed) // jak sie zmienilo vy to odbija od sufitu
        {
            std::cout << "ODBICIE OD SUFITU\n";
        }
        if (pilka.collidePaddle(pal)) // zwraca true gdy trafila w paletke
        {
            std::cout << "HIT PADDLE\n";
        }

        if (pilka.getY() - pilka.getRadius() > HEIGHT)// czy cala pilka jest juz pod dolna krawedzia okna?
        {
            std::cout << "MISS! KONIEC GRY\n";
            break;// wychodzimy z glownej petli, koniec programu
        }

        klatka++; //kolejna klatka
        if (klatka % 30 == 0) // co 30 klatke (2 razy na sekunde) wypisuje dane pilki
        {
            std::cout << "x= " << pilka.getX() << " y= " << pilka.getY()
                      << " vx= " << pilka.getVx() << " vy= " << pilka.getVy() << std::endl;
        }
        window.clear(sf::Color(20, 20, 30)); // czysci okno ciemnym kolorem
        pal.draw(window);// rysuje paletke
        pilka.draw(window);// rysuje pilke
        window.display();//pokazuje calosc na ekranie
    }
    return 0;
}