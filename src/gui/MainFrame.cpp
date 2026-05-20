#include "MainFrame.h"
#include "AddEventDialog.h"
#include "EventDetailsDialog.h"
#include <wx/artprov.h>
#include <wx/imaglist.h>

MainFrame::MainFrame(const wxString& title, EventManager* manager)
    : wxFrame(NULL, wxID_ANY, title, wxDefaultPosition, wxSize(1150, 700)),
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

    wxBoxSizer* contentSizer = new wxBoxSizer(wxHORIZONTAL);
    wxBoxSizer* leftSizer = new wxBoxSizer(wxVERTICAL);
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

    btnComplete = new wxButton(mainPanel, wxID_ANY, " Zakoncz / Ocen", wxDefaultPosition, wxSize(160, 40));
    btnComplete->SetBitmap(wxArtProvider::GetBitmap(wxART_TICK_MARK, wxART_BUTTON));
    btnComplete->SetBackgroundColour(wxColour(23, 162, 184));
    btnComplete->SetForegroundColour(*wxWHITE);
    btnComplete->Bind(wxEVT_BUTTON, &MainFrame::OnCompleteEvent, this);

    btnSizer->Add(btnAdd, 0, wxRIGHT, 15);
    btnSizer->Add(btnDelete, 0, wxRIGHT, 15);
    btnSizer->Add(btnComplete, 0, 0, 0);

    leftSizer->Add(btnSizer, 0, wxALL, 20);

    listView = new wxListView(mainPanel, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxLC_REPORT | wxBORDER_SUNKEN);
    listView->InsertColumn(0, "Typ", wxLIST_FORMAT_LEFT, 120);
    listView->InsertColumn(1, "Nazwa", wxLIST_FORMAT_LEFT, 230);
    listView->InsertColumn(2, "Data", wxLIST_FORMAT_LEFT, 110);
    listView->InsertColumn(3, "Lokalizacja / Termin", wxLIST_FORMAT_LEFT, 160);
    listView->InsertColumn(4, "Prowadzacy / Szczegoly", wxLIST_FORMAT_LEFT, 200);

    wxImageList* imageList = new wxImageList(16, 16, true);
    imageList->Add(wxArtProvider::GetBitmap(wxART_FOLDER, wxART_LIST, wxSize(16, 16)));
    imageList->Add(wxArtProvider::GetBitmap(wxART_NORMAL_FILE, wxART_LIST, wxSize(16, 16)));
    listView->AssignImageList(imageList, wxIMAGE_LIST_SMALL);
    listView->Bind(wxEVT_LIST_ITEM_ACTIVATED, &MainFrame::OnItemActivated, this);

    leftSizer->Add(listView, 1, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 20);
    contentSizer->Add(leftSizer, 3, wxEXPAND);

    sidebarScroll = new wxScrolledWindow(mainPanel, wxID_ANY, wxDefaultPosition, wxSize(280, -1), wxBORDER_SUNKEN);
    sidebarScroll->SetBackgroundColour(*wxWHITE);
    sidebarScroll->SetScrollRate(0, 10);
    sidebarSizer = new wxBoxSizer(wxVERTICAL);
    sidebarScroll->SetSizer(sidebarSizer);

    contentSizer->Add(sidebarScroll, 1, wxEXPAND | wxTOP | wxRIGHT | wxBOTTOM, 20);

    mainSizer->Add(contentSizer, 1, wxEXPAND);
    mainPanel->SetSizer(mainSizer);
}

void MainFrame::RefreshList() {
    eventManager->SortEventsByDate();
    listView->DeleteAllItems();
    const auto& events = eventManager->GetEvents();

    for (size_t i = 0; i < events.size(); ++i) {
        std::string type = events[i]->GetEventType();
        int iconIndex = (type == "Wyklad" || type == "Laboratorium" || type == "Cwiczenia") ? 0 : 1;

        listView->InsertItem(i, type, iconIndex);

        wxString displayTitle = events[i]->GetTitle();
        if (events[i]->IsDone()) {
            wxString suffix = events[i]->GetGrade().empty() ? "[ZALICZONE]" : "[OCENA: " + events[i]->GetGrade() + "]";
            displayTitle += " " + suffix;
        }

        listView->SetItem(i, 1, displayTitle);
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

        if (events[i]->IsDone()) {
            listView->SetItemTextColour(i, wxColour(150, 150, 150));
        } else {
            listView->SetItemTextColour(i, *wxBLACK);
        }
    }

    UpdateStatistics();
    UpdateSidebar();
}

void MainFrame::UpdateSidebar() {
    sidebarSizer->Clear(true);

    wxStaticText* sidebarTitle = new wxStaticText(sidebarScroll, wxID_ANY, "Najblizsze wydarzenia");
    wxFont titleFont = sidebarTitle->GetFont();
    titleFont.SetPointSize(12);
    titleFont.MakeBold();
    sidebarTitle->SetFont(titleFont);
    sidebarTitle->SetForegroundColour(wxColour(45, 62, 80));
    sidebarSizer->Add(sidebarTitle, 0, wxTOP | wxLEFT | wxRIGHT | wxALIGN_CENTER_HORIZONTAL, 15);

    wxDateTime today = wxDateTime::Today();
    wxDateTime nextWeek = today + wxTimeSpan::Days(7);
    int thisWeekCount = 0;

    const auto& events = eventManager->GetEvents();

    for (auto ev : events) {
        if (ev->IsDone()) continue;

        wxDateTime eventDate;
        wxString dateStr = ev->GetDate();

        if (eventDate.ParseISODate(dateStr) || eventDate.ParseFormat(dateStr, "%d.%m.%Y")) {
            if (eventDate.IsValid() && eventDate >= today && eventDate <= nextWeek) {
                thisWeekCount++;
            }
        }
    }

    wxStaticText* lblWeekCount = new wxStaticText(sidebarScroll, wxID_ANY, wxString::Format("W tym tygodniu: %d", thisWeekCount));
    wxFont countFont = lblWeekCount->GetFont();
    countFont.MakeBold();
    lblWeekCount->SetFont(countFont);
    lblWeekCount->SetForegroundColour(wxColour(100, 100, 100));
    sidebarSizer->Add(lblWeekCount, 0, wxBOTTOM | wxLEFT | wxRIGHT | wxALIGN_CENTER_HORIZONTAL, 15);

    wxDateTime tomorrow = today + wxTimeSpan::Days(1);
    wxString tomorrowISO = tomorrow.FormatISODate();
    wxString tomorrowDot = tomorrow.Format("%d.%m.%Y");

    size_t count = 0;

    for (auto ev : events) {
        if (ev->IsDone()) continue;
        if (count >= 4) break;

        wxString eventDateStr = ev->GetDate();
        bool isTomorrow = (eventDateStr == tomorrowISO || eventDateStr == tomorrowDot);

        wxStaticBox* cardBox = new wxStaticBox(sidebarScroll, wxID_ANY, ev->GetEventType());

        if (isTomorrow) {
            cardBox->SetBackgroundColour(wxColour(255, 230, 230));
        } else {
            cardBox->SetBackgroundColour(wxColour(245, 245, 245));
        }

        wxStaticBoxSizer* cardSizer = new wxStaticBoxSizer(cardBox, wxVERTICAL);

        wxStaticText* lblTitle = new wxStaticText(cardBox, wxID_ANY, ev->GetTitle());
        wxFont fTitle = lblTitle->GetFont();
        fTitle.MakeBold();
        if (isTomorrow) {
            fTitle.SetPointSize(fTitle.GetPointSize() + 1);
        }
        lblTitle->SetFont(fTitle);
        cardSizer->Add(lblTitle, 0, wxBOTTOM, 5);

        wxString dateLabelText = isTomorrow ? "Data: JUTRO!" : "Data: " + eventDateStr;
        wxStaticText* lblDate = new wxStaticText(cardBox, wxID_ANY, dateLabelText);

        if (isTomorrow) {
            lblDate->SetForegroundColour(wxColour(200, 40, 40));
            wxFont fDate = lblDate->GetFont();
            fDate.MakeBold();
            lblDate->SetFont(fDate);
        } else {
            lblDate->SetForegroundColour(wxColour(120, 120, 120));
        }
        cardSizer->Add(lblDate, 0, wxBOTTOM, 3);

        sidebarSizer->Add(cardSizer, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 10);
        count++;
    }

    sidebarScroll->Layout();
}

void MainFrame::OnCompleteEvent(wxCommandEvent& event) {
    long item = listView->GetNextItem(-1, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
    if (item != -1) {
        auto ev = eventManager->GetEvents()[item];
        if (!ev->IsDone()) {
            wxTextEntryDialog dialog(this, "Podaj ocene (zostaw puste, jesli brak oceny):", "Zakoncz wydarzenie", "");
            if (dialog.ShowModal() == wxID_OK) {
                ev->SetDone(true);
                ev->SetGrade(dialog.GetValue().ToStdString());
                eventManager->SaveToFile();
                RefreshList();
            }
        } else {
            wxMessageBox("To wydarzenie jest juz zakonczone.", "Informacja", wxOK | wxICON_INFORMATION);
        }
    } else {
        wxMessageBox("Wybierz wydarzenie z listy.", "Informacja", wxOK | wxICON_INFORMATION);
    }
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