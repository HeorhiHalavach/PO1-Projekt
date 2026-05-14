#include "MainFrame.h"
#include "AddEventDialog.h"
#include "EventDetailsDialog.h"
#include <wx/artprov.h>
#include <wx/imaglist.h>

MainFrame::MainFrame(const wxString& title, EventManager* manager)
    : wxFrame(NULL, wxID_ANY, title, wxDefaultPosition, wxSize(1000, 700)),
      eventManager(manager) {

    wxInitAllImageHandlers();

    SetupMenu();
    SetupControls();

    CreateStatusBar(1);

    RefreshList();

    Bind(wxEVT_MENU, &MainFrame::OnExit, this, wxID_EXIT);
}

void MainFrame::SetupMenu() {
    wxMenu* menuFile = new wxMenu;
    menuFile->Append(wxID_EXIT, "Wyjscie\tCtrl-Q");

    wxMenuBar* menuBar = new wxMenuBar;
    menuBar->Append(menuFile, "Plik");
    SetMenuBar(menuBar);
}

void MainFrame::SetupControls() {
    wxPanel* mainPanel = new wxPanel(this);
    mainPanel->SetBackgroundColour(wxColour(245, 245, 245));
    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);

    wxPanel* headerPanel = new wxPanel(mainPanel);
    headerPanel->SetBackgroundColour(wxColour(45, 62, 80));
    wxBoxSizer* headerSizer = new wxBoxSizer(wxHORIZONTAL);

    wxStaticText* headerText = new wxStaticText(headerPanel, wxID_ANY, "Student Assistant");
    headerText->SetForegroundColour(*wxWHITE);
    wxFont headerFont = headerText->GetFont();
    headerFont.SetPointSize(20);
    headerFont.MakeBold();
    headerText->SetFont(headerFont);

    headerSizer->Add(headerText, 0, wxALL | wxALIGN_CENTER_VERTICAL, 25);
    headerPanel->SetSizer(headerSizer);

    mainSizer->Add(headerPanel, 0, wxEXPAND);

    wxBoxSizer* btnSizer = new wxBoxSizer(wxHORIZONTAL);

    btnAdd = new wxButton(mainPanel, wxID_ANY, " Dodaj wydarzenie", wxDefaultPosition, wxSize(160, 40));
    btnAdd->SetBitmap(wxArtProvider::GetBitmap(wxART_PLUS, wxART_BUTTON));
    btnAdd->SetBackgroundColour(wxColour(40, 167, 69));
    btnAdd->SetForegroundColour(*wxWHITE);
    btnAdd->Bind(wxEVT_BUTTON, &MainFrame::OnAddEvent, this);

    btnDelete = new wxButton(mainPanel, wxID_ANY, " Usun wydarzenie", wxDefaultPosition, wxSize(160, 40));
    btnDelete->SetBitmap(wxArtProvider::GetBitmap(wxART_DELETE, wxART_BUTTON));
    btnDelete->SetBackgroundColour(wxColour(220, 53, 69));
    btnDelete->SetForegroundColour(*wxWHITE);
    btnDelete->Bind(wxEVT_BUTTON, &MainFrame::OnDeleteEvent, this);

    btnSizer->Add(btnAdd, 0, wxRIGHT, 15);
    btnSizer->Add(btnDelete, 0, 0, 0);

    mainSizer->Add(btnSizer, 0, wxALL, 20);

    listView = new wxListView(mainPanel, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxLC_REPORT | wxBORDER_SUNKEN);
    listView->InsertColumn(0, "Typ", wxLIST_FORMAT_LEFT, 140);
    listView->InsertColumn(1, "Nazwa", wxLIST_FORMAT_LEFT, 250);
    listView->InsertColumn(2, "Data", wxLIST_FORMAT_LEFT, 110);
    listView->InsertColumn(3, "Lokalizacja / Termin", wxLIST_FORMAT_LEFT, 200);
    listView->InsertColumn(4, "Prowadzacy / Szczegoly", wxLIST_FORMAT_LEFT, 250);

    wxImageList* imageList = new wxImageList(16, 16, true);
    imageList->Add(wxArtProvider::GetBitmap(wxART_FOLDER, wxART_LIST, wxSize(16, 16)));
    imageList->Add(wxArtProvider::GetBitmap(wxART_NORMAL_FILE, wxART_LIST, wxSize(16, 16)));

    listView->AssignImageList(imageList, wxIMAGE_LIST_SMALL);
    listView->Bind(wxEVT_LIST_ITEM_ACTIVATED, &MainFrame::OnItemActivated, this);

    mainSizer->Add(listView, 1, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 20);
    mainPanel->SetSizer(mainSizer);
}

void MainFrame::RefreshList() {
    listView->DeleteAllItems();
    const auto& events = eventManager->GetEvents();

    for (size_t i = 0; i < events.size(); ++i) {
        std::string type = events[i]->GetEventType();
        int iconIndex = (type == "Wyklad" || type == "Laboratorium" || type == "Cwiczenia") ? 0 : 1;

        listView->InsertItem(i, type, iconIndex);
        listView->SetItem(i, 1, events[i]->GetTitle());
        listView->SetItem(i, 2, events[i]->GetDate());

        if (type == "Wyklad") {
            auto e = static_cast<Wyklad*>(events[i]);
            listView->SetItem(i, 3, "Sala: " + e->GetSala());
            listView->SetItem(i, 4, "Wykladowca: " + e->GetWykladowca());
        } else if (type == "Laboratorium") {
            auto e = static_cast<Laboratorium*>(events[i]);
            listView->SetItem(i, 3, "Sala: " + e->GetSala());
            listView->SetItem(i, 4, "Prowadzacy: " + e->GetProwadzacy());
        } else if (type == "Cwiczenia") {
            auto e = static_cast<Cwiczenia*>(events[i]);
            listView->SetItem(i, 3, "Sala: " + e->GetSala());
            listView->SetItem(i, 4, "Temat: " + e->GetTemat());
        } else if (type == "Projekt") {
            auto e = static_cast<Projekt*>(events[i]);
            listView->SetItem(i, 3, "Termin: " + e->GetTerminOddania());
            listView->SetItem(i, 4, "Technologia: " + e->GetTechnologia());
        } else if (type == "Praca domowa") {
            auto e = static_cast<PracaDomowa*>(events[i]);
            listView->SetItem(i, 3, "Termin: " + e->GetTerminOddania());
            listView->SetItem(i, 4, "Przedmiot: " + e->GetPrzedmiot());
        }
    }

    UpdateStatistics();
}

void MainFrame::OnAddEvent(wxCommandEvent& event) {
    AddEventDialog dialog(this);
    if (dialog.ShowModal() == wxID_OK) {
        std::string type = dialog.GetEventType();
        std::string title = dialog.GetEventTitle();
        std::string date = dialog.GetEventDate();
        std::string p1 = dialog.GetExtra1();
        std::string p2 = dialog.GetExtra2();

        if (type == "Wyklad") eventManager->AddEvent(new Wyklad(title, date, p1, p2));
        else if (type == "Laboratorium") eventManager->AddEvent(new Laboratorium(title, date, p1, p2));
        else if (type == "Cwiczenia") eventManager->AddEvent(new Cwiczenia(title, date, p1, p2));
        else if (type == "Projekt") eventManager->AddEvent(new Projekt(title, date, p1, p2));
        else if (type == "Praca domowa") eventManager->AddEvent(new PracaDomowa(title, date, p1, p2));

        eventManager->SaveToFile();
        RefreshList();
    }
}

void MainFrame::OnDeleteEvent(wxCommandEvent& event) {
    long item = listView->GetNextItem(-1, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
    if (item != -1) {
        wxMessageDialog dialog(this, "Czy na pewno chcesz usunac to wydarzenie?", "Potwierdzenie", wxYES_NO | wxICON_QUESTION);
        if (dialog.ShowModal() == wxID_YES) {
            eventManager->DeleteEvent(static_cast<size_t>(item));
            eventManager->SaveToFile();
            RefreshList();
        }
    } else {
        wxMessageBox("Wybierz wydarzenie do usuniecia z listy.", "Informacja", wxOK | wxICON_INFORMATION);
    }
}

void MainFrame::OnItemActivated(wxListEvent& event) {
    long index = event.GetIndex();
    const auto& events = eventManager->GetEvents();
    if (index >= 0 && index < static_cast<long>(events.size())) {
        EventDetailsDialog dialog(this, events[index]);
        dialog.ShowModal();
    }
}

void MainFrame::UpdateStatistics() {
    int zajecia = 0, zadania = 0;
    for (auto ev : eventManager->GetEvents()) {
        std::string type = ev->GetEventType();
        if (type == "Wyklad" || type == "Laboratorium" || type == "Cwiczenia") zajecia++;
        else zadania++;
    }
    SetStatusText(wxString::Format("Statystyki - Zaplanowane zajecia: %d | Projekty i zadania: %d", zajecia, zadania));
}

void MainFrame::OnExit(wxCommandEvent& event) {
    Close(true);
}