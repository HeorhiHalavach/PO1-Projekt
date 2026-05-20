#include "EventDetailsDialog.h"
#include <wx/valnum.h>

EventDetailsDialog::EventDetailsDialog(wxWindow* parent, Event* ev)
    : wxDialog(parent, wxID_ANY, "Karta wydarzenia", wxDefaultPosition, wxSize(400, 380)) {

    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);

    wxStaticText* lblTitle = new wxStaticText(this, wxID_ANY, ev->GetTitle());
    wxFont titleFont = lblTitle->GetFont();
    titleFont.MakeBold();
    titleFont.MakeLarger();
    titleFont.MakeLarger();
    lblTitle->SetFont(titleFont);
    mainSizer->Add(lblTitle, 0, wxALIGN_CENTER | wxTOP | wxLEFT | wxRIGHT, 20);

    wxString subtitle = "Typ: " + ev->GetEventType() + "   |   Data: " + ev->GetDate();
    wxStaticText* lblSubtitle = new wxStaticText(this, wxID_ANY, subtitle);
    mainSizer->Add(lblSubtitle, 0, wxALIGN_CENTER | wxBOTTOM, 15);

    mainSizer->Add(new wxStaticLine(this), 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 15);

    wxFlexGridSizer* gridSizer = new wxFlexGridSizer(0, 2, 10, 20);

    std::string type = ev->GetEventType();
    if (type == "Wyklad") {
        auto e = static_cast<Wyklad*>(ev);
        gridSizer->Add(new wxStaticText(this, wxID_ANY, "Sala:"), 0, wxALIGN_RIGHT);
        gridSizer->Add(new wxStaticText(this, wxID_ANY, e->GetSala()), 1, wxEXPAND);
        gridSizer->Add(new wxStaticText(this, wxID_ANY, "Wykladowca:"), 0, wxALIGN_RIGHT);
        gridSizer->Add(new wxStaticText(this, wxID_ANY, e->GetWykladowca()), 1, wxEXPAND);
    } else if (type == "Laboratorium") {
        auto e = static_cast<Laboratorium*>(ev);
        gridSizer->Add(new wxStaticText(this, wxID_ANY, "Sala:"), 0, wxALIGN_RIGHT);
        gridSizer->Add(new wxStaticText(this, wxID_ANY, e->GetSala()), 1, wxEXPAND);
        gridSizer->Add(new wxStaticText(this, wxID_ANY, "Prowadzacy:"), 0, wxALIGN_RIGHT);
        gridSizer->Add(new wxStaticText(this, wxID_ANY, e->GetProwadzacy()), 1, wxEXPAND);
    } else if (type == "Cwiczenia") {
        auto e = static_cast<Cwiczenia*>(ev);
        gridSizer->Add(new wxStaticText(this, wxID_ANY, "Sala:"), 0, wxALIGN_RIGHT);
        gridSizer->Add(new wxStaticText(this, wxID_ANY, e->GetSala()), 1, wxEXPAND);
        gridSizer->Add(new wxStaticText(this, wxID_ANY, "Temat:"), 0, wxALIGN_RIGHT);
        gridSizer->Add(new wxStaticText(this, wxID_ANY, e->GetTemat()), 1, wxEXPAND);
    } else if (type == "Projekt") {
        auto e = static_cast<Projekt*>(ev);
        gridSizer->Add(new wxStaticText(this, wxID_ANY, "Termin oddania:"), 0, wxALIGN_RIGHT);
        gridSizer->Add(new wxStaticText(this, wxID_ANY, e->GetTerminOddania()), 1, wxEXPAND);
        gridSizer->Add(new wxStaticText(this, wxID_ANY, "Technologia:"), 0, wxALIGN_RIGHT);
        gridSizer->Add(new wxStaticText(this, wxID_ANY, e->GetTechnologia()), 1, wxEXPAND);
    } else if (type == "Praca domowa") {
        auto e = static_cast<PracaDomowa*>(ev);
        gridSizer->Add(new wxStaticText(this, wxID_ANY, "Termin oddania:"), 0, wxALIGN_RIGHT);
        gridSizer->Add(new wxStaticText(this, wxID_ANY, e->GetTerminOddania()), 1, wxEXPAND);
        gridSizer->Add(new wxStaticText(this, wxID_ANY, "Przedmiot:"), 0, wxALIGN_RIGHT);
        gridSizer->Add(new wxStaticText(this, wxID_ANY, e->GetPrzedmiot()), 1, wxEXPAND);
    }

    gridSizer->Add(new wxStaticText(this, wxID_ANY, "Status:"), 0, wxALIGN_RIGHT);

    wxString statusText = ev->IsDone() ? "Zakonczone" : "W trakcie";
    wxStaticText* lblStatus = new wxStaticText(this, wxID_ANY, statusText);

    if (ev->IsDone()) {
        double gradeVal;
        if (!ev->GetGrade().empty() && wxString(ev->GetGrade()).ToDouble(&gradeVal) && gradeVal < 3.0) {
            lblStatus->SetForegroundColour(wxColour(220, 53, 69));
            wxFont statusFont = lblStatus->GetFont();
            statusFont.MakeBold();
            lblStatus->SetFont(statusFont);
        } else {
            lblStatus->SetForegroundColour(wxColour(40, 167, 69));
        }
    } else {
        lblStatus->SetForegroundColour(wxColour(23, 162, 184));
    }
    gridSizer->Add(lblStatus, 1, wxEXPAND);

    if (ev->IsDone() && !ev->GetGrade().empty()) {
        gridSizer->Add(new wxStaticText(this, wxID_ANY, "Ocena:"), 0, wxALIGN_RIGHT);
        wxStaticText* lblGrade = new wxStaticText(this, wxID_ANY, ev->GetGrade());
        lblGrade->SetForegroundColour(wxColour(45, 62, 80));
        wxFont gradeFont = lblGrade->GetFont();
        gradeFont.MakeBold();
        lblGrade->SetFont(gradeFont);
        gridSizer->Add(lblGrade, 1, wxEXPAND);
    }

    mainSizer->Add(gridSizer, 1, wxALIGN_CENTER | wxALL, 10);

    wxButton* btnClose = new wxButton(this, wxID_OK, "Zamknij");
    mainSizer->Add(btnClose, 0, wxALIGN_CENTER | wxALL, 20);

    SetSizer(mainSizer);
}