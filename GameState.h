#pragma once                         
#include <SFML/Graphics.hpp>       
#include <vector>                  
#include <string>                   
#include "Paletka.h"                
#include "Pilka.h"
#include "Stone.h"

struct BlockData// male pudelko na dane jednego bloku
{
    float x, y; // pozycja bloku
    int hp;// ile zyc ma blok
};
class GameState // "zdjecie" gry: same liczby, bez rysowania i kolizji
{
private:
    sf::Vector2f paddlePosition; // pozycja paletki
    sf::Vector2f ballPosition;// pozycja pilki
    sf::Vector2f ballVelocity;// predkosc pilki (zeby po wczytaniu leciala w ta sama strone)
    std::vector<BlockData> blocks;// dane wszystkich blokow

public:
    void capture(const Paletka& p, const Pilka& b, const std::vector<Stone>& stones); // zrob zdjecie gry
    bool saveToFile(const std::string& filename);// zapisz zdjecie do pliku
    bool loadFromFile(const std::string& filename);// wczytaj zdjecie z pliku
    void apply(Paletka& p, Pilka& b, std::vector<Stone>& stones, sf::Vector2f rozmiarBloku);// wstaw zdjecie z powrotem do gry
};