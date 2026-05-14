#pragma once
#include <wx/wx.h>
#include <wx/statline.h>
#include "../core/Events.h"

class EventDetailsDialog : public wxDialog {
public:
    EventDetailsDialog(wxWindow* parent, Event* ev);
};