#pragma once
#include "Events.h"
#include <vector>
#include <string>

class EventManager {
private:
    std::vector<Event*> events;
    std::string filename;

public:
    EventManager(const std::string& file);
    ~EventManager();

    void AddEvent(Event* event);
    const std::vector<Event*>& GetEvents() const;
    void SaveToFile() const;
    void LoadFromFile();
    void DeleteEvent(size_t index);
    void SortEventsByDate();
};