#pragma once
#include <wx/wx.h>
#include <wx/listctrl.h>
#include "../core/EventManager.h"

class MainFrame : public wxFrame {
private:
    EventManager* eventManager;
    wxListView* listView;
    wxButton* btnAdd;
    wxButton* btnDelete;
    wxButton* btnComplete;

    wxScrolledWindow* sidebarScroll;
    wxBoxSizer* sidebarSizer;

    void SetupMenu();
    void SetupControls();
    void RefreshList();
    void UpdateStatistics();
    void UpdateSidebar();

    void OnExit(wxCommandEvent& event);
    void OnAddEvent(wxCommandEvent& event);
    void OnDeleteEvent(wxCommandEvent& event);
    void OnCompleteEvent(wxCommandEvent& event);
    void OnItemActivated(wxListEvent& event);

public:
    MainFrame(const wxString& title, EventManager* manager);
};