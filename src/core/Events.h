/**
* @file Events.h
 * @brief Definicje klas reprezentujących różne typy wydarzeń (zajęcia, projekty, zadania).
 * * Plik zawiera bazową klasę abstrakcyjną Event oraz klasy pochodne,
 * które pozwalają na zarządzanie harmonogramem studenta.
 */

#pragma once
#include <string>

/**
 * @class Event
 * @brief Abstrakcyjna klasa bazowa reprezentująca ogólne wydarzenie.
 * * Klasa przechowuje podstawowe informacje o wydarzeniu, takie jak tytuł,
 * data, status ukończenia oraz ewentualna ocena.
 */

class Event {
protected:
    std::string title;  ///< Tytuł wydarzenia
    std::string date;   ///< Data wydarzenia w formacie YYYY-MM-DD lub DD.MM.YYYY
    bool isDone;    ///< Status ukończenia (true - zakończone, false - w trakcie)
    std::string grade;      ///< Ocena uzyskana za wydarzenie (opcjonalna)
public:
    /**
     * @brief Konstruktor klasy Event.
     * @param t Tytuł wydarzenia.
     * @param d Data wydarzenia.
     */
    Event(const std::string& t, const std::string& d) : title(t), date(d), isDone(false), grade("") {}
    /**
     * @brief Wirtualny destruktor klasy Event.
     */
    virtual ~Event() {}
    /**
     * @brief Pobiera typ wydarzenia.
     * @return Zwraca typ wydarzenia w postaci ciągu znaków (np. "Wyklad").
     */
    virtual std::string GetEventType() const = 0;
    /**
     * @brief Pobiera tytuł wydarzenia.
     * @return Tytuł wydarzenia.
     */
    std::string GetTitle() const { return title; }
    /**
     * @brief Pobiera datę wydarzenia.
     * @return Data wydarzenia.
     */
    std::string GetDate() const { return date; }
    /**
     * @brief Sprawdza, czy wydarzenie jest zakończone.
     * @return true jeśli zakończone, false w przeciwnym razie.
     */
    bool IsDone() const { return isDone; }
    /**
     * @brief Ustawia status ukończenia wydarzenia.
     * @param d Nowy status (true - zakończone).
     */
    void SetDone(bool d) { isDone = d; }
    /**
     * @brief Pobiera ocenę za wydarzenie.
     * @return Zwraca ocenę w postaci ciągu znaków.
     */
    std::string GetGrade() const { return grade; }
    /**
     * @brief Ustawia ocenę za wydarzenie.
     * @param g String reprezentujący ocenę.
     */
    void SetGrade(const std::string& g) { grade = g; }
};

/**
 * @class Wyklad
 * @brief Klasa reprezentująca wykład. Dziedziczy po klasie Event.
 */
class Wyklad : public Event {
private:
    std::string sala;   ///< Numer sali wykładowej
    std::string wykladowca;     ///< Imię i nazwisko wykładowcy
public:
    /**
     * @brief Konstruktor klasy Wyklad.
     * @param t Tytuł wykładu.
     * @param d Data wykładu.
     * @param s Numer sali.
     * @param w Imię i nazwisko wykładowcy.
     */
    Wyklad(const std::string& t, const std::string& d, const std::string& s, const std::string& w) : Event(t, d), sala(s), wykladowca(w) {}
    std::string GetEventType() const override { return "Wyklad"; }
    std::string GetSala() const { return sala; }
    std::string GetWykladowca() const { return wykladowca; }
};

/**
 * @class Laboratorium
 * @brief Klasa reprezentująca zajęcia laboratoryjne. Dziedziczy po klasie Event.
 */
class Laboratorium : public Event {
private:
    std::string sala;   ///< Numer sali laboratoryjnej
    std::string prowadzacy;     ///< Imię i nazwisko prowadzącego
public:
    Laboratorium(const std::string& t, const std::string& d, const std::string& s, const std::string& p) : Event(t, d), sala(s), prowadzacy(p) {}
    std::string GetEventType() const override { return "Laboratorium"; }
    std::string GetSala() const { return sala; }
    std::string GetProwadzacy() const { return prowadzacy; }
};

/**
 * @class Cwiczenia
 * @brief Klasa reprezentująca ćwiczenia. Dziedziczy po klasie Event.
 */
class Cwiczenia : public Event {
private:
    std::string sala;   ///< Numer sali
    std::string temat;      ///< Temat ćwiczeń
public:
    Cwiczenia(const std::string& t, const std::string& d, const std::string& s, const std::string& tem) : Event(t, d), sala(s), temat(tem) {}
    std::string GetEventType() const override { return "Cwiczenia"; }
    std::string GetSala() const { return sala; }
    std::string GetTemat() const { return temat; }
};

/**
 * @class Projekt
 * @brief Klasa reprezentująca projekt akademicki. Dziedziczy po klasie Event.
 */
class Projekt : public Event {
private:
    std::string terminOddania;  ///< Ostateczny termin oddania projektu
    std::string technologia;    ///< Główna technologia używana w projekcie
public:
    Projekt(const std::string& t, const std::string& d, const std::string& term, const std::string& tech) : Event(t, d), terminOddania(term), technologia(tech) {}
    std::string GetEventType() const override { return "Projekt"; }
    std::string GetTerminOddania() const { return terminOddania; }
    std::string GetTechnologia() const { return technologia; }
};

/**
 * @class PracaDomowa
 * @brief Klasa reprezentująca pracę domową. Dziedziczy po klasie Event.
 */
class PracaDomowa : public Event {
private:
    std::string terminOddania;  ///< Termin oddania pracy domowej
    std::string przedmiot;  ///< Nazwa przedmiotu
public:
    PracaDomowa(const std::string& t, const std::string& d, const std::string& term, const std::string& p) : Event(t, d), terminOddania(term), przedmiot(p) {}
    std::string GetEventType() const override { return "Praca domowa"; }
    std::string GetTerminOddania() const { return terminOddania; }
    std::string GetPrzedmiot() const { return przedmiot; }
};