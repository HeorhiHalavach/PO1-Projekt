/**
* @file AddEventDialog.h
 * @brief Definicja okna dialogowego do dodawania nowych wydarzeń.
 */

#pragma once
#include <wx/wx.h>
#include <wx/datectrl.h>

/**
 * @class AddEventDialog
 * @brief Klasa okna dialogowego (formularza) dla tworzenia wydarzeń.
 * * Klasa dziedziczy po wxDialog. Zapewnia formularz z dynamicznie zmieniającymi
 * się etykietami w zależności od wybranego typu wydarzenia.
 */
class AddEventDialog : public wxDialog {
private:
    wxTextCtrl* titleCtrl;  ///< Pole tekstowe dla tytułu
    wxDatePickerCtrl* dateCtrl;     ///< Kontrolka wyboru daty z kalendarza
    wxChoice* typeChoice;   ///< Rozwijana lista wyboru typu wydarzenia
    wxStaticText* lblExtra1;    ///< Dynamiczna etykieta dla pierwszego atrybutu (np. Sala)
    wxTextCtrl* extra1Ctrl;     ///< Pole tekstowe dla pierwszego atrybutu
    wxStaticText* lblExtra2;    ///< Dynamiczna etykieta dla drugiego atrybutu (np. Prowadzący)
    wxTextCtrl* extra2Ctrl;     ///< Pole tekstowe dla drugiego atrybutu

    /**
     * @brief Obsługuje zmianę typu wydarzenia w rozwijanej liście (aktualizuje etykiety).
     * @param event Zdarzenie wyboru z listy.
     */
    void OnTypeChange(wxCommandEvent& event);

public:
    /**
     * @brief Konstruktor okna dialogowego dodawania wydarzenia.
     * @param parent Wskaźnik na okno nadrzędne (MainFrame).
     */
    AddEventDialog(wxWindow* parent);

    std::string GetEventTitle() const;  ///< Zwraca wprowadzony tytuł
    std::string GetEventDate() const;   ///< Zwraca wybraną datę w formacie ISO
    std::string GetEventType() const;   ///< Zwraca wybrany typ wydarzenia
    std::string GetExtra1() const;      ///< Zwraca wartość pierwszego pola dodatkowego
    std::string GetExtra2() const;      ///< Zwraca wartość drugiego pola dodatkowego
};