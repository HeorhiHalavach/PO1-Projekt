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

    MainFrame *frame = new MainFrame("Student Assistant", manager);
    frame->Show(true);
    return true;
}

int MyApp::OnExit() {
    delete manager;
    return wxApp::OnExit();
}