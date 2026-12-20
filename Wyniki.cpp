#include "Wyniki.h"
#include <fstream>                   
#include <iostream>                  
#include <string>    

const int ILE_POKAZAC = 5;//ile ostatnich wynikow pokaze sie na ekranie  

Wyniki::Wyniki()
{
    m_fontOk = font.openFromFile("arial.ttf");//proboje wczytac czcionke
    if (!m_fontOk)
    {
        std::cout << "Nie moge wczytac arial.ttf (ekran wynikow bedzie pusty)\n";
    }
    std::ifstream file("wyniki.txt"); //otwiera plik z wynikami (moze go jeszcze nie byc)
    int x;
    while (file >> x)// czyta liczby, az sie skoncza
    {
        m_lista.push_back(x);
    }
}

void Wyniki::dodaj(int punkty)
{
    m_lista.push_back(punkty);// dopisuje do listy w pamieci
    std::ofstream file("wyniki.txt", std::ios::app);// otwiera plik w trybie "dopisz na koncu"
    file << punkty << "\n";// jeden wynik w jednej linii
}

void Wyniki::draw(sf::RenderWindow& window)
{
    if (!m_fontOk)// bez czcionki nic nie narysujemy
        return;

    sf::Text tytul(font);// naglowek
    tytul.setString("Ostatnie wyniki");
    tytul.setCharacterSize(36);
    tytul.setFillColor(sf::Color::Cyan);
    tytul.setPosition(sf::Vector2f(250.f, 60.f));
    window.draw(tytul);

    if (m_lista.empty())// jeszcze nie bylo zadnej partii
    {
        sf::Text brak(font);
        brak.setString("Brak wynikow - zagraj partie");
        brak.setCharacterSize(24);
        brak.setPosition(sf::Vector2f(250.f, 160.f));
        window.draw(brak);
    }
    else
    {
        int ile = (int)m_lista.size();// ile wynikow mamy
        if (ile > ILE_POKAZAC)
            ile = ILE_POKAZAC;// pokazujemy najwyzej 5
        for (int i = 0; i < ile; i++)
        {
            int wynik = m_lista[m_lista.size() - 1 - i]; // od konca listy, czyli od najnowszego
            sf::Text linia(font);
            linia.setString(std::to_string(i + 1) + ". " + std::to_string(wynik) + " pkt");
            linia.setCharacterSize(26);
            linia.setPosition(sf::Vector2f(250.f, 140.f + i * 45.f));
            window.draw(linia);
        }
    }

    sf::Text stopka(font);// podpowiedz na dole
    stopka.setString("ESC - powrot do menu");
    stopka.setCharacterSize(18);
    stopka.setFillColor(sf::Color(180, 180, 180));
    stopka.setPosition(sf::Vector2f(250.f, 500.f));
    window.draw(stopka);
}