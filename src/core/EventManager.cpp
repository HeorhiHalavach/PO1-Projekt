#include "EventManager.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <tuple>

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

void EventManager::SortEventsByDate() {
    std::sort(events.begin(), events.end(), [](Event* a, Event* b) {
        if (a->IsDone() != b->IsDone()) return a->IsDone() < b->IsDone();

        auto parseDate = [](const std::string& d) {
            int y = 0, m = 0, day = 0;
            if (d.length() >= 10) {
                if (d[4] == '-') {
                    y = std::stoi(d.substr(0, 4));
                    m = std::stoi(d.substr(5, 2));
                    day = std::stoi(d.substr(8, 2));
                } else if (d[2] == '.') {
                    day = std::stoi(d.substr(0, 2));
                    m = std::stoi(d.substr(3, 2));
                    y = std::stoi(d.substr(6, 4));
                }
            }
            return std::make_tuple(y, m, day);
        };
        return parseDate(a->GetDate()) < parseDate(b->GetDate());
    });
}

void EventManager::SaveToFile() const {
    std::ofstream file(filename);
    if (!file.is_open()) return;

    for (const auto& ev : events) {
        file << ev->GetEventType() << ";" << ev->GetTitle() << ";" << ev->GetDate() << ";"
             << ev->IsDone() << ";" << ev->GetGrade() << ";";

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
        std::string type, title, date, isDoneStr, grade, p1, p2;

        std::getline(ss, type, ';');
        std::getline(ss, title, ';');
        std::getline(ss, date, ';');
        std::getline(ss, isDoneStr, ';');
        std::getline(ss, grade, ';');
        std::getline(ss, p1, ';');
        std::getline(ss, p2, ';');

        Event* newEvent = nullptr;
        if (type == "Wyklad") newEvent = new Wyklad(title, date, p1, p2);
        else if (type == "Laboratorium") newEvent = new Laboratorium(title, date, p1, p2);
        else if (type == "Cwiczenia") newEvent = new Cwiczenia(title, date, p1, p2);
        else if (type == "Projekt") newEvent = new Projekt(title, date, p1, p2);
        else if (type == "Praca domowa") newEvent = new PracaDomowa(title, date, p1, p2);

        if (newEvent) {
            newEvent->SetDone(isDoneStr == "1");
            newEvent->SetGrade(grade);
            events.push_back(newEvent);
        }
    }
}

void EventManager::DeleteEvent(size_t index) {
    if (index < events.size()) {
        delete events[index];
        events.erase(events.begin() + index);
    }
}