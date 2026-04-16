#include "ui/EntryFormView.h"

EntryFormView::EntryFormView(wxWindow* parent)
    : wxDialog(parent, wxID_ANY, "New Password Entry", wxDefaultPosition, wxSize(420, 360)) {
    auto* sizer = new wxBoxSizer(wxVERTICAL);

    categoryCtrl = new wxTextCtrl(this, wxID_ANY);
    nameCtrl = new wxTextCtrl(this, wxID_ANY);
    usernameCtrl = new wxTextCtrl(this, wxID_ANY);
    websiteCtrl = new wxTextCtrl(this, wxID_ANY);
    notesCtrl = new wxTextCtrl(this, wxID_ANY, "", wxDefaultPosition, wxSize(-1, 100), wxTE_MULTILINE);

    sizer->Add(new wxStaticText(this, wxID_ANY, "Category"), 0, wxALL, 10);
    sizer->Add(categoryCtrl, 0, wxEXPAND | wxLEFT | wxRIGHT, 10);
    sizer->Add(new wxStaticText(this, wxID_ANY, "Account Name"), 0, wxALL, 10);
    sizer->Add(nameCtrl, 0, wxEXPAND | wxLEFT | wxRIGHT, 10);
    sizer->Add(new wxStaticText(this, wxID_ANY, "Username"), 0, wxALL, 10);
    sizer->Add(usernameCtrl, 0, wxEXPAND | wxLEFT | wxRIGHT, 10);
    sizer->Add(new wxStaticText(this, wxID_ANY, "Website"), 0, wxALL, 10);
    sizer->Add(websiteCtrl, 0, wxEXPAND | wxLEFT | wxRIGHT, 10);
    sizer->Add(new wxStaticText(this, wxID_ANY, "Notes"), 0, wxALL, 10);
    sizer->Add(notesCtrl, 1, wxEXPAND | wxLEFT | wxRIGHT, 10);
    sizer->Add(CreateButtonSizer(wxOK | wxCANCEL), 0, wxEXPAND | wxALL, 10);

    SetSizerAndFit(sizer);
}

PasswordEntry EntryFormView::BuildEntry(const wxString& encryptedPassword) const {
    return PasswordEntry(
        categoryCtrl->GetValue(),
        nameCtrl->GetValue(),
        usernameCtrl->GetValue(),
        encryptedPassword,
        websiteCtrl->GetValue(),
        notesCtrl->GetValue());
}
