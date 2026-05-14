#pragma once
#include <wx/wx.h>
#include <wx/datectrl.h>

class AddEventDialog : public wxDialog {
private:
    wxTextCtrl* titleCtrl;
    wxDatePickerCtrl* dateCtrl;
    wxChoice* typeChoice;
    wxStaticText* lblExtra1;
    wxTextCtrl* extra1Ctrl;
    wxStaticText* lblExtra2;
    wxTextCtrl* extra2Ctrl;

    void OnTypeChange(wxCommandEvent& event);

public:
    AddEventDialog(wxWindow* parent);

    std::string GetEventTitle() const;
    std::string GetEventDate() const;
    std::string GetEventType() const;
    std::string GetExtra1() const;
    std::string GetExtra2() const;
};