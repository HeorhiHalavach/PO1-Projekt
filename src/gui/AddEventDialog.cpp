#include "AddEventDialog.h"

AddEventDialog::AddEventDialog(wxWindow* parent)
    : wxDialog(parent, wxID_ANY, "Dodaj nowe wydarzenie", wxDefaultPosition, wxSize(450, 350)) {

    wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);
    wxFlexGridSizer* gridSizer = new wxFlexGridSizer(5, 2, 10, 10);

    gridSizer->Add(new wxStaticText(this, wxID_ANY, "Nazwa:"), 0, wxALIGN_CENTER_VERTICAL);
    titleCtrl = new wxTextCtrl(this, wxID_ANY);
    gridSizer->Add(titleCtrl, 1, wxEXPAND);

    gridSizer->Add(new wxStaticText(this, wxID_ANY, "Data:"), 0, wxALIGN_CENTER_VERTICAL);
    dateCtrl = new wxDatePickerCtrl(this, wxID_ANY);
    gridSizer->Add(dateCtrl, 1, wxEXPAND);

    gridSizer->Add(new wxStaticText(this, wxID_ANY, "Typ:"), 0, wxALIGN_CENTER_VERTICAL);
    wxArrayString choices;
    choices.Add("Wyklad");
    choices.Add("Laboratorium");
    choices.Add("Cwiczenia");
    choices.Add("Projekt");
    choices.Add("Praca domowa");
    typeChoice = new wxChoice(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, choices);
    typeChoice->SetSelection(0);
    gridSizer->Add(typeChoice, 1, wxEXPAND);

    lblExtra1 = new wxStaticText(this, wxID_ANY, "Sala:");
    gridSizer->Add(lblExtra1, 0, wxALIGN_CENTER_VERTICAL);
    extra1Ctrl = new wxTextCtrl(this, wxID_ANY);
    gridSizer->Add(extra1Ctrl, 1, wxEXPAND);

    lblExtra2 = new wxStaticText(this, wxID_ANY, "Wykladowca:");
    gridSizer->Add(lblExtra2, 0, wxALIGN_CENTER_VERTICAL);
    extra2Ctrl = new wxTextCtrl(this, wxID_ANY);
    gridSizer->Add(extra2Ctrl, 1, wxEXPAND);

    gridSizer->AddGrowableCol(1, 1);

    mainSizer->Add(gridSizer, 1, wxALL | wxEXPAND, 15);
    mainSizer->Add(CreateButtonSizer(wxOK | wxCANCEL), 0, wxALL | wxALIGN_CENTER, 10);

    SetSizer(mainSizer);

    typeChoice->Bind(wxEVT_CHOICE, &AddEventDialog::OnTypeChange, this);
}

void AddEventDialog::OnTypeChange(wxCommandEvent& event) {
    wxString sel = typeChoice->GetStringSelection();

    if (sel == "Wyklad") {
        lblExtra1->SetLabel("Sala:");
        lblExtra2->SetLabel("Wykladowca:");
    } else if (sel == "Laboratorium") {
        lblExtra1->SetLabel("Sala:");
        lblExtra2->SetLabel("Prowadzacy:");
    } else if (sel == "Cwiczenia") {
        lblExtra1->SetLabel("Sala:");
        lblExtra2->SetLabel("Temat:");
    } else if (sel == "Projekt") {
        lblExtra1->SetLabel("Termin oddania:");
        lblExtra2->SetLabel("Technologia:");
    } else if (sel == "Praca domowa") {
        lblExtra1->SetLabel("Termin oddania:");
        lblExtra2->SetLabel("Przedmiot:");
    }

    this->Layout();
}

std::string AddEventDialog::GetEventTitle() const { return titleCtrl->GetValue().ToStdString(); }
std::string AddEventDialog::GetEventDate() const { return dateCtrl->GetValue().FormatISODate().ToStdString(); }
std::string AddEventDialog::GetEventType() const { return typeChoice->GetStringSelection().ToStdString(); }
std::string AddEventDialog::GetExtra1() const { return extra1Ctrl->GetValue().ToStdString(); }
std::string AddEventDialog::GetExtra2() const { return extra2Ctrl->GetValue().ToStdString(); }