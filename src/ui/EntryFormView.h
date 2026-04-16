#pragma once

#include <wx/wx.h>

#include "models/PasswordEntry.h"

class EntryFormView : public wxDialog {
public:
    explicit EntryFormView(wxWindow* parent);

    PasswordEntry BuildEntry(const wxString& encryptedPassword) const;

private:
    wxTextCtrl* categoryCtrl {};
    wxTextCtrl* nameCtrl {};
    wxTextCtrl* usernameCtrl {};
    wxTextCtrl* websiteCtrl {};
    wxTextCtrl* notesCtrl {};
};
