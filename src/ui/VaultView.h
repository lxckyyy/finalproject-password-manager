#pragma once

#include <wx/splitter.h>
#include <wx/treectrl.h>
#include <wx/wx.h>

class AppController;
class PasswordEntry;

class TreeNodeData : public wxTreeItemData {
public:
    TreeNodeData(bool entryNode, const wxString& nodeLabel);

    bool isEntry;
    wxString label;
};

class VaultView : public wxFrame {
public:
    explicit VaultView(AppController* controller);

private:
    void BuildInterface();
    void PopulateTree();
    void UpdateDetails();
    void ClearDetails(const wxString& title);
    wxStaticText* CreateInfoLabel(const wxString& text);

    void OnItemSelect(wxTreeEvent& event);
    void OnTogglePassword(wxCommandEvent& event);

    AppController* controller;
    wxTreeCtrl* sidebar {};
    wxPanel* rightPanel {};
    wxStaticText* displayTitle {};
    wxStaticText* displayCategory {};
    wxStaticText* displayUsername {};
    wxStaticText* displayWebsite {};
    wxStaticText* displayCipher {};
    wxTextCtrl* displayPassword {};
    wxTextCtrl* displayNotes {};
    wxButton* toggleButton {};
    bool showPlainPassword;
    const PasswordEntry* selectedEntry {};
};
