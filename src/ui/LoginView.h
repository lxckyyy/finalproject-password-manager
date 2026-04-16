#pragma once

#include <wx/wx.h>

class LoginView : public wxDialog {
public:
    explicit LoginView(wxWindow* parent);

    wxString GetMasterPassword() const;

private:
    wxStaticText* titleLabel {};
    wxTextCtrl* passwordCtrl {};
};
