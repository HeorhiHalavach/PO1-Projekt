#pragma once
#include <string>

class Event {
protected:
    std::string title;
    std::string date;
    bool isDone;
    std::string grade;
public:
    Event(const std::string& t, const std::string& d) : title(t), date(d), isDone(false), grade("") {}
    virtual ~Event() {}
    virtual std::string GetEventType() const = 0;
    std::string GetTitle() const { return title; }
    std::string GetDate() const { return date; }
    bool IsDone() const { return isDone; }
    void SetDone(bool d) { isDone = d; }
    std::string GetGrade() const { return grade; }
    void SetGrade(const std::string& g) { grade = g; }
};

class Wyklad : public Event {
private:
    std::string sala;
    std::string wykladowca;
public:
    Wyklad(const std::string& t, const std::string& d, const std::string& s, const std::string& w) : Event(t, d), sala(s), wykladowca(w) {}
    std::string GetEventType() const override { return "Wyklad"; }
    std::string GetSala() const { return sala; }
    std::string GetWykladowca() const { return wykladowca; }
};

class Laboratorium : public Event {
private:
    std::string sala;
    std::string prowadzacy;
public:
    Laboratorium(const std::string& t, const std::string& d, const std::string& s, const std::string& p) : Event(t, d), sala(s), prowadzacy(p) {}
    std::string GetEventType() const override { return "Laboratorium"; }
    std::string GetSala() const { return sala; }
    std::string GetProwadzacy() const { return prowadzacy; }
};

class Cwiczenia : public Event {
private:
    std::string sala;
    std::string temat;
public:
    Cwiczenia(const std::string& t, const std::string& d, const std::string& s, const std::string& tem) : Event(t, d), sala(s), temat(tem) {}
    std::string GetEventType() const override { return "Cwiczenia"; }
    std::string GetSala() const { return sala; }
    std::string GetTemat() const { return temat; }
};

class Projekt : public Event {
private:
    std::string terminOddania;
    std::string technologia;
public:
    Projekt(const std::string& t, const std::string& d, const std::string& term, const std::string& tech) : Event(t, d), terminOddania(term), technologia(tech) {}
    std::string GetEventType() const override { return "Projekt"; }
    std::string GetTerminOddania() const { return terminOddania; }
    std::string GetTechnologia() const { return technologia; }
};

class PracaDomowa : public Event {
private:
    std::string terminOddania;
    std::string przedmiot;
public:
    PracaDomowa(const std::string& t, const std::string& d, const std::string& term, const std::string& p) : Event(t, d), terminOddania(term), przedmiot(p) {}
    std::string GetEventType() const override { return "Praca domowa"; }
    std::string GetTerminOddania() const { return terminOddania; }
    std::string GetPrzedmiot() const { return przedmiot; }
};