#include <wx/wx.h>
#include "core/EventManager.h"
#include "gui/MainFrame.h"

class MyApp : public wxApp {
private:
    EventManager* manager;
public:
    virtual bool OnInit();
    virtual int OnExit();
};

wxIMPLEMENT_APP(MyApp);

bool MyApp::OnInit() {
    manager = new EventManager("events.csv");
    manager->LoadFromFile();

    if (manager->GetEvents().empty()) {
        manager->AddEvent(new Wyklad("Podstawy Programowania", "15.05.2026", "A1", "dr Jan Kowalski"));
        manager->AddEvent(new Laboratorium("Laboratorium PO1", "16.05.2026", "L3", "mgr Anna Nowak"));
        manager->AddEvent(new Projekt("Aplikacja GUI", "20.06.2026", "23:59", "C++ / wxWidgets"));
        manager->SaveToFile();
    }

    MainFrame *frame = new MainFrame("Student Assistant", manager);
    frame->Show(true);
    return true;
}

int MyApp::OnExit() {
    delete manager;
    return wxApp::OnExit();
}