#pragma once
#include <string>

/**
 * @brief Bazowa abstrakcyjna klasa reprezentujaca ogolne wydarzenie.
 */
class Event {
protected:
    std::string title;
    std::string date;

public:
    Event(const std::string& t, const std::string& d) : title(t), date(d) {}
    virtual ~Event() = default;

    /**
     * @brief Zwraca typ wydarzenia w postaci tekstu.
     */
    virtual std::string GetEventType() const = 0;

    std::string GetTitle() const { return title; }
    std::string GetDate() const { return date; }
};

/**
 * @brief Klasa reprezentujaca Wyklad (Lekcje teoretyczna).
 */
class Wyklad : public Event {
private:
    std::string sala;
    std::string wykladowca;

public:
    Wyklad(const std::string& t, const std::string& d, const std::string& s, const std::string& w)
        : Event(t, d), sala(s), wykladowca(w) {}

    std::string GetEventType() const override { return "Wyklad"; }

    std::string GetSala() const { return sala; }
    std::string GetWykladowca() const { return wykladowca; }
};

/**
 * @brief Klasa reprezentujaca Laboratorium (Zajecia praktyczne przy komputerze).
 */
class Laboratorium : public Event {
private:
    std::string sala;
    std::string prowadzacy;

public:
    Laboratorium(const std::string& t, const std::string& d, const std::string& s, const std::string& p)
        : Event(t, d), sala(s), prowadzacy(p) {}

    std::string GetEventType() const override { return "Laboratorium"; }

    std::string GetSala() const { return sala; }
    std::string GetProwadzacy() const { return prowadzacy; }
};

/**
 * @brief Klasa reprezentujaca Cwiczenia (Zajecia rachunkowe/teoretyczne).
 */
class Cwiczenia : public Event {
private:
    std::string sala;
    std::string temat;

public:
    Cwiczenia(const std::string& t, const std::string& d, const std::string& s, const std::string& tem)
        : Event(t, d), sala(s), temat(tem) {}

    std::string GetEventType() const override { return "Cwiczenia"; }

    std::string GetSala() const { return sala; }
    std::string GetTemat() const { return temat; }
};

/**
 * @brief Klasa reprezentujaca Projekt (Zadanie dlugoterminowe).
 */
class Projekt : public Event {
private:
    std::string terminOddania;
    std::string technologia;

public:
    Projekt(const std::string& t, const std::string& d, const std::string& termin, const std::string& tech)
        : Event(t, d), terminOddania(termin), technologia(tech) {}

    std::string GetEventType() const override { return "Projekt"; }

    std::string GetTerminOddania() const { return terminOddania; }
    std::string GetTechnologia() const { return technologia; }
};

/**
 * @brief Klasa reprezentujaca Prace Domowa (Krotkie zadanie do wykonania w domu).
 */
class PracaDomowa : public Event {
private:
    std::string terminOddania;
    std::string przedmiot;

public:
    PracaDomowa(const std::string& t, const std::string& d, const std::string& termin, const std::string& przedm)
        : Event(t, d), terminOddania(termin), przedmiot(przedm) {}

    std::string GetEventType() const override { return "Praca domowa"; }

    std::string GetTerminOddania() const { return terminOddania; }
    std::string GetPrzedmiot() const { return przedmiot; }
};