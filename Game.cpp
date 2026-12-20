#include "Game.h"
#include <iostream>                
#include "GameState.h" //zrzut stanu gry do zapisu i odczyt
const float SZEROKOSC = 800.f; //okno jest w main ale game musi znac jego rozmiar
const float WYSOKOSC = 600.f;    

Game::Game()
    : m_paletka(400.f, 560.f, 100.f, 20.f, 8.f),// paletka: x, y, szerokosc, wysokosc, predkosc
      m_pilka(400.f, 350.f, 4.f, 3.f, 8.f),// pilka: x, y, vx, vy, promien
      m_koniec(false) //na starcie gra trwa
{
    const int ILOSC_KOLUMN = 6;                     
    const int ILOSC_WIERSZY = 7;                    
    const float ROZMIAR_BLOKU_Y = 25.f;             
    const float ROZMIAR_BLOKU_X = (SZEROKOSC - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;
    m_rozmiarBloku = sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y);//zapamietuje rozmiar bloku na pozniej
    for (int y = 0; y < ILOSC_WIERSZY; y++)// petla po rzedach od gory
    {
        for (int x = 0; x < ILOSC_KOLUMN; x++)// w kazdym rzedzie petla po kolumnach
        {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);        
            float posY = y * (ROZMIAR_BLOKU_Y + 2.f) + 50.f;      
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;//zycia bloku
            // emplace_back tworzy blok od razu na koncu listy, z samych argumentow konstruktora
            m_bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), L);
        }
    }
    m_blokiNaStart = (int)m_bloki.size();
}
void Game::update(sf::Time dt)
{
    (void)dt;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
    {
        m_paletka.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
    {
        m_paletka.moveRight();
    }
    m_paletka.clampToBounds(SZEROKOSC);// paletka nie moze wyjsc poza okno
    m_pilka.move();// pilka robi krok
    m_pilka.collideWalls(SZEROKOSC, WYSOKOSC);// odbicia od scian i sufitu
    if (m_pilka.collidePaddle(m_paletka))// true, gdy trafila w paletke
    {
        std::cout << "HIT PADDLE\n";
    }
    // kolizje z blokami; iterator wskazuje na kolejny blok na liscie
    for (auto it = m_bloki.begin(); it != m_bloki.end(); ++it)
    {
        if (m_pilka.collideStone(*it))//czy pilka uderzyla w ten blok? (*it = sam blok)
        {
            it->trafienie();// blok traci zycie
            std::cout << "HIT BLOCK\n";
            if (it->isDestroyed())// jak zniszczony to usuwa go z listy
            {
                m_bloki.erase(it);
            }
            break; // tylko jeden blok na klatke (po erase iterator juz nie jest wazny)
        }
    }
    if (m_pilka.getY() - m_pilka.getRadius() > WYSOKOSC)// czy cala pilka pod dolna krawedzia okna?
    {
        std::cout << "MISS! KONIEC GRY\n";
        m_koniec = true;// main dowie sie o tym przez isOver()
    }
}
void Game::render(sf::RenderTarget& target)
{
    for (const auto& blok : m_bloki)// rysuje kazdy blok
    {
        blok.draw(target);
    }
    m_paletka.draw(target);//paletke
    m_pilka.draw(target);//pilke
}

bool Game::isOver() const
{
    return m_koniec;
}

void Game::saveGame()
{
    GameState stan;//pusty zrzut stanu
    stan.capture(m_paletka, m_pilka, m_bloki);//przepisuje dane z gry
    if (stan.saveToFile("zapis.txt"))//zapisuje zrzut do pliku
    {
        std::cout << "Gra zapisana!\n";
    }
    else {
        std::cout << "Nie udalo sie zapisac gry!\n";
    }
}

bool Game::loadGame()
{
    GameState stan; //pusty zrzut stanu
    if(!stan.loadFromFile("zapis.txt"))//proboje wczytac plik do zrzutu
    {
        std::cout << "Nie udalo sie wczytac gry\n";
        return false; //nie wczytano, nic nie zmieniam
    }
    stan.apply(m_paletka,m_pilka,m_bloki,m_rozmiarBloku); //przepisuje zrzut do prawdziwych obiektow
    m_koniec = false; //wczytana gra trwa
    std::cout << "Gra wczytana!\n";
    return true;
}

int Game::getScore() const
{
    return m_blokiNaStart - (int)m_bloki.size();
}