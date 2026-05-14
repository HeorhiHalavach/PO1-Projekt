#pragma once
#include <vector>
#include <string>
#include "Events.h"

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
};