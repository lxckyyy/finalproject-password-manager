#include "ui/LoginView.h"

LoginView::LoginView(wxWindow* parent)
    : wxDialog(parent, wxID_ANY, "Master Password", wxDefaultPosition, wxSize(380, 190)) {
    auto* sizer = new wxBoxSizer(wxVERTICAL);

    titleLabel = new wxStaticText(this, wxID_ANY, "Enter the master password to open your vault");
    titleLabel->SetFont(wxFont(12, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
    sizer->Add(titleLabel, 0, wxALL, 16);

    passwordCtrl = new wxTextCtrl(this, wxID_ANY, "", wxDefaultPosition, wxDefaultSize, wxTE_PASSWORD);
    sizer->Add(passwordCtrl, 0, wxEXPAND | wxLEFT | wxRIGHT, 16);

    sizer->Add(CreateButtonSizer(wxOK | wxCANCEL), 0, wxEXPAND | wxALL, 16);
    SetSizerAndFit(sizer);
    Centre();
    passwordCtrl->SetFocus();
}

wxString LoginView::GetMasterPassword() const {
    return passwordCtrl->GetValue();
}
