/**
* @file MainFrame.h
 * @brief Definicja głównego okna aplikacji (MainFrame).
 * * Plik zawiera deklarację klasy MainFrame, która jest głównym elementem
 * interfejsu graficznego użytkownika (GUI). Odpowiada za wyświetlanie
 * listy wydarzeń, panelu bocznego oraz integrację z EventManager.
 */

#pragma once
#include <wx/wx.h>
#include <wx/listctrl.h>
#include "../core/EventManager.h"

/**
 * @class MainFrame
 * @brief Główne okno aplikacji dziedziczące po wxFrame.
 * * Klasa zarządza wszystkimi głównymi kontrolkami interfejsu (lista, przyciski,
 * panel boczny) oraz obsługuje zdarzenia generowane przez użytkownika.
 */
class MainFrame : public wxFrame {
private:
    EventManager* eventManager;     ///< Wskaźnik na menedżera wydarzeń (logika biznesowa)
    wxListView* listView;   ///< Lista wyświetlająca wszystkie wydarzenia w formie tabeli
    wxButton* btnAdd;   ///< Przycisk do dodawania nowego wydarzenia
    wxButton* btnDelete;    ///< Przycisk do usuwania zaznaczonego wydarzenia
    wxButton* btnComplete;  ///< Przycisk do oznaczania wydarzenia jako zakończone/ocenione

    wxScrolledWindow* sidebarScroll;    ///< Przewijany panel boczny dla najbliższych wydarzeń
    wxBoxSizer* sidebarSizer;   ///< Sizer zarządzający układem w panelu bocznym

    /**
     * @brief Konfiguruje górne menu aplikacji (np. Plik -> Wyjście).
     */
    void SetupMenu();

    /**
     * @brief Inicjalizuje i rozmieszcza wszystkie kontrolki interfejsu w oknie.
     */
    void SetupControls();

    /**
     * @brief Odświeża główną listę wydarzeń po modyfikacji danych.
     */
    void RefreshList();

    /**
     * @brief Aktualizuje pasek stanu (statystyki zrealizowanych zadań).
     */
    void UpdateStatistics();

    /**
     * @brief Aktualizuje panel boczny wyświetlający wydarzenia na najbliższe 7 dni.
     */
    void UpdateSidebar();

    void OnExit(wxCommandEvent& event);     ///< Obsługa zamknięcia aplikacji
    void OnAddEvent(wxCommandEvent& event);     ///< Obsługa kliknięcia przycisku "Dodaj"
    void OnDeleteEvent(wxCommandEvent& event);      ///< Obsługa kliknięcia przycisku "Usuń"
    void OnCompleteEvent(wxCommandEvent& event);    ///< Obsługa kliknięcia przycisku "Zakończ / Oceń"
    void OnItemActivated(wxListEvent& event);   ///< Obsługa podwójnego kliknięcia na element listy

public:
    /**
     * @brief Konstruktor głównego okna aplikacji.
     * @param title Tytuł okna.
     * @param manager Wskaźnik na zainicjalizowany obiekt EventManager.
     */
    MainFrame(const wxString& title, EventManager* manager);
};