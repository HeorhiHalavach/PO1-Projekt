/**
* @file EventManager.h
 * @brief Definicja klasy EventManager zarządzającej listą wydarzeń.
 * * Plik zawiera deklarację klasy odpowiedzialnej za przechowywanie wydarzeń,
 * operacje na nich (dodawanie, usuwanie, sortowanie) oraz ich trwałe
 * zapisywanie i odczytywanie z pliku CSV.
 */

#pragma once
#include "Events.h"
#include <vector>
#include <string>

/**
 * @class EventManager
 * @brief Klasa zarządzająca kolekcją wydarzeń.
 * * Klasa zapewnia interfejs do zarządzania wskaźnikami na obiekty bazowe Event.
 * Odpowiada za cykl życia obiektów, ich sortowanie oraz synchronizację
 * z bazą danych w formie pliku tekstowego.
 */
class EventManager {
private:
    std::vector<Event*> events;     ///< Wektor przechowujący wskaźniki na wydarzenia
    std::string filename;   ///< Ścieżka do pliku, w którym zapisywane są dane

public:
    /**
     * @brief Konstruktor klasy EventManager.
     * @param file Nazwa (lub ścieżka) pliku, z którego będą ładowane i do którego będą zapisywane dane.
     */
    EventManager(const std::string& file);

    /**
     * @brief Destruktor klasy EventManager.
     * * Odpowiada za zwolnienie pamięci zajmowanej przez wszystkie obiekty wydarzeń,
     * aby zapobiec wyciekom pamięci (memory leaks).
     */
    ~EventManager();

    /**
     * @brief Dodaje nowe wydarzenie do kolekcji.
     * @param event Wskaźnik na nowo utworzone wydarzenie (np. obiekt klasy Wyklad, Projekt itp.).
     */
    void AddEvent(Event* event);

    /**
     * @brief Pobiera aktualną listę wydarzeń.
     * @return Stała referencja do wektora przechowującego wskaźniki na wydarzenia.
     */
    const std::vector<Event*>& GetEvents() const;

    /**
     * @brief Zapisuje wszystkie wydarzenia z kolekcji do pliku (bazy danych).
     * * Metoda iteruje po wszystkich wydarzeniach i zapisuje ich stan, w tym
     * typ, atrybuty, status ukończenia oraz ewentualną ocenę do pliku CSV.
     */
    void SaveToFile() const;

    /**
     * @brief Wczytuje wydarzenia z pliku do kolekcji.
     * * Metoda czyści obecną listę wydarzeń, po czym odczytuje plik baza danych
     * linia po linii, odtwarzając obiekty polimorficzne odpowiednich typów.
     */
    void LoadFromFile();

    /**
     * @brief Usuwa wydarzenie z kolekcji na podstawie jego indeksu.
     * @param index Indeks wydarzenia w wektorze, które ma zostać usunięte i zniszczone.
     */
    void DeleteEvent(size_t index);

    /**
     * @brief Sortuje wydarzenia na liście.
     * * Wydarzenia są sortowane rosnąco według daty. Wydarzenia oznaczone
     * jako zakończone (IsDone() == true) są przesuwane na sam koniec listy.
     */
    void SortEventsByDate();
};