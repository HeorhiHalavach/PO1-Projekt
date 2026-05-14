#include "EventManager.h"
#include <fstream>
#include <sstream>

EventManager::EventManager(const std::string& file) : filename(file) {}

EventManager::~EventManager() {
    for (auto event : events) {
        delete event;
    }
    events.clear();
}

void EventManager::AddEvent(Event* event) {
    events.push_back(event);
}

const std::vector<Event*>& EventManager::GetEvents() const {
    return events;
}

void EventManager::SaveToFile() const {
    std::ofstream file(filename);
    if (!file.is_open()) return;

    for (const auto& ev : events) {
        file << ev->GetEventType() << ";" << ev->GetTitle() << ";" << ev->GetDate() << ";";
        
        std::string type = ev->GetEventType();
        if (type == "Wyklad") {
            auto e = static_cast<Wyklad*>(ev);
            file << e->GetSala() << ";" << e->GetWykladowca() << "\n";
        } else if (type == "Laboratorium") {
            auto e = static_cast<Laboratorium*>(ev);
            file << e->GetSala() << ";" << e->GetProwadzacy() << "\n";
        } else if (type == "Cwiczenia") {
            auto e = static_cast<Cwiczenia*>(ev);
            file << e->GetSala() << ";" << e->GetTemat() << "\n";
        } else if (type == "Projekt") {
            auto e = static_cast<Projekt*>(ev);
            file << e->GetTerminOddania() << ";" << e->GetTechnologia() << "\n";
        } else if (type == "Praca domowa") {
            auto e = static_cast<PracaDomowa*>(ev);
            file << e->GetTerminOddania() << ";" << e->GetPrzedmiot() << "\n";
        }
    }
}

void EventManager::LoadFromFile() {
    for (auto event : events) {
        delete event;
    }
    events.clear();

    std::ifstream file(filename);
    if (!file.is_open()) return;

    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string type, title, date, p1, p2;

        std::getline(ss, type, ';');
        std::getline(ss, title, ';');
        std::getline(ss, date, ';');
        std::getline(ss, p1, ';');
        std::getline(ss, p2, ';');

        if (type == "Wyklad") {
            events.push_back(new Wyklad(title, date, p1, p2));
        } else if (type == "Laboratorium") {
            events.push_back(new Laboratorium(title, date, p1, p2));
        } else if (type == "Cwiczenia") {
            events.push_back(new Cwiczenia(title, date, p1, p2));
        } else if (type == "Projekt") {
            events.push_back(new Projekt(title, date, p1, p2));
        } else if (type == "Praca domowa") {
            events.push_back(new PracaDomowa(title, date, p1, p2));
        }
    }
}

void EventManager::DeleteEvent(size_t index) {
    if (index < events.size()) {
        delete events[index];
        events.erase(events.begin() + index);
    }
}