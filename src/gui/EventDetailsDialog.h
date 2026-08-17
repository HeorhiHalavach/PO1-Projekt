/**
* @file EventDetailsDialog.h
 * @brief Definicja okna dialogowego prezentującego szczegóły wydarzenia.
 */

#pragma once
#include <wx/wx.h>
#include <wx/statline.h>
#include "../core/Events.h"

/**
 * @class EventDetailsDialog
 * @brief Klasa okna dialogowego typu "tylko do odczytu".
 * * Otwiera się po dwukrotnym kliknięciu na wydarzenie w głównej liście.
 * Formatuje i wyświetla wszystkie dostępne informacje o konkretnym obiekcie,
 * włączając w to status ukończenia i ewentualną ocenę (podświetlaną na kolorowo).
 */
class EventDetailsDialog : public wxDialog {
public:
    /**
     * @brief Konstruktor okna szczegółów wydarzenia.
     * @param parent Wskaźnik na okno nadrzędne (MainFrame).
     * @param ev Wskaźnik na obiekt wydarzenia, którego dane mają zostać wyświetlone.
     */
    EventDetailsDialog(wxWindow* parent, Event* ev);
};