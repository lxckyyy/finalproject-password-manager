#include "ui/VaultView.h"

#include "app/AppController.h"
#include "models/PasswordEntry.h"

TreeNodeData::TreeNodeData(bool entryNode, const wxString& nodeLabel)
    : isEntry(entryNode), label(nodeLabel) {}

VaultView::VaultView(AppController* appController)
    : wxFrame(nullptr, wxID_ANY, "VaultExplorer Pro", wxDefaultPosition, wxSize(950, 620)),
      controller(appController),
      showPlainPassword(false) {
    CreateStatusBar();
    SetStatusText("Vault ready");
    BuildInterface();
    PopulateTree();
}

void VaultView::BuildInterface() {
    auto* splitter = new wxSplitterWindow(this, wxID_ANY);

    sidebar = new wxTreeCtrl(
        splitter,
        wxID_ANY,
        wxDefaultPosition,
        wxDefaultSize,
        wxTR_HAS_BUTTONS | wxTR_SINGLE | wxTR_LINES_AT_ROOT);

    rightPanel = new wxPanel(splitter, wxID_ANY);
    rightPanel->SetBackgroundColour(wxColour(8, 30, 63));

    auto* mainSizer = new wxBoxSizer(wxVERTICAL);

    displayTitle = new wxStaticText(rightPanel, wxID_ANY, "Select an Entry");
    displayTitle->SetFont(wxFont(20, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
    displayTitle->SetForegroundColour(*wxWHITE);

    displayCategory = CreateInfoLabel("Category: -");
    displayUsername = CreateInfoLabel("Username: -");
    displayWebsite = CreateInfoLabel("Website: -");
    displayCipher = CreateInfoLabel("Cipher: -");

    auto* passwordLabel = new wxStaticText(rightPanel, wxID_ANY, "Password");
    passwordLabel->SetForegroundColour(wxColour(210, 220, 235));
    passwordLabel->SetFont(wxFont(11, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));

    displayPassword = new wxTextCtrl(
        rightPanel,
        wxID_ANY,
        "",
        wxDefaultPosition,
        wxSize(-1, 36),
        wxTE_READONLY);

    toggleButton = new wxButton(rightPanel, wxID_ANY, "Show Password");

    auto* notesLabel = new wxStaticText(rightPanel, wxID_ANY, "Notes");
    notesLabel->SetForegroundColour(wxColour(210, 220, 235));
    notesLabel->SetFont(wxFont(11, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));

    displayNotes = new wxTextCtrl(
        rightPanel,
        wxID_ANY,
        "",
        wxDefaultPosition,
        wxSize(-1, 140),
        wxTE_MULTILINE | wxTE_READONLY);

    mainSizer->Add(displayTitle, 0, wxALL, 24);
    mainSizer->Add(displayCategory, 0, wxLEFT | wxRIGHT | wxBOTTOM, 24);
    mainSizer->Add(displayUsername, 0, wxLEFT | wxRIGHT | wxBOTTOM, 24);
    mainSizer->Add(displayWebsite, 0, wxLEFT | wxRIGHT | wxBOTTOM, 24);
    mainSizer->Add(displayCipher, 0, wxLEFT | wxRIGHT | wxBOTTOM, 24);
    mainSizer->Add(passwordLabel, 0, wxLEFT | wxRIGHT | wxTOP, 24);
    mainSizer->Add(displayPassword, 0, wxEXPAND | wxLEFT | wxRIGHT | wxTOP, 24);
    mainSizer->Add(toggleButton, 0, wxLEFT | wxRIGHT | wxTOP, 24);
    mainSizer->Add(notesLabel, 0, wxLEFT | wxRIGHT | wxTOP, 24);
    mainSizer->Add(displayNotes, 1, wxEXPAND | wxALL, 24);

    rightPanel->SetSizer(mainSizer);

    splitter->SplitVertically(sidebar, rightPanel, 290);

    sidebar->Bind(wxEVT_TREE_SEL_CHANGED, &VaultView::OnItemSelect, this);
    toggleButton->Bind(wxEVT_BUTTON, &VaultView::OnTogglePassword, this);
}

void VaultView::PopulateTree() {
    sidebar->DeleteAllItems();

    wxTreeItemId root = sidebar->AddRoot(
        "Password Manager",
        -1,
        -1,
        new TreeNodeData(false, "root"));

    for (const auto& category : controller->GetCategories()) {
        wxTreeItemId categoryNode = sidebar->AppendItem(
            root,
            category,
            -1,
            -1,
            new TreeNodeData(false, category));

        for (const auto* entry : controller->GetEntriesByCategory(category)) {
            sidebar->AppendItem(
                categoryNode,
                entry->GetDisplayName(),
                -1,
                -1,
                new TreeNodeData(true, entry->GetDisplayName()));
        }
    }

    sidebar->ExpandAll();
}

void VaultView::UpdateDetails() {
    if (selectedEntry == nullptr) {
        ClearDetails("Select an Entry");
        return;
    }

    displayTitle->SetLabel(selectedEntry->GetDisplayName());
    displayCategory->SetLabel("Category: " + selectedEntry->GetCategory());
    displayUsername->SetLabel("Username: " + selectedEntry->GetUsername());
    displayWebsite->SetLabel("Website: " + selectedEntry->GetWebsite());
    displayCipher->SetLabel("Cipher: " + controller->GetCipherName());
    displayPassword->SetValue(
        showPlainPassword
            ? controller->DecryptPassword(selectedEntry->GetEncryptedPassword())
            : selectedEntry->GetEncryptedPassword());
    displayNotes->SetValue(selectedEntry->GetNotes());
    toggleButton->SetLabel(showPlainPassword ? "Hide Password" : "Show Decrypted Password");
    SetStatusText("Viewing: " + selectedEntry->GetDisplayName());
    rightPanel->Layout();
}

void VaultView::ClearDetails(const wxString& title) {
    selectedEntry = nullptr;
    showPlainPassword = false;
    displayTitle->SetLabel(title);
    displayCategory->SetLabel("Category: -");
    displayUsername->SetLabel("Username: -");
    displayWebsite->SetLabel("Website: -");
    displayCipher->SetLabel("Cipher: -");
    displayPassword->SetValue("");
    displayNotes->SetValue("");
    toggleButton->SetLabel("Show Password");
    rightPanel->Layout();
}

wxStaticText* VaultView::CreateInfoLabel(const wxString& text) {
    auto* label = new wxStaticText(rightPanel, wxID_ANY, text);
    label->SetForegroundColour(wxColour(210, 220, 235));
    label->SetFont(wxFont(12, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL));
    return label;
}

void VaultView::OnItemSelect(wxTreeEvent& event) {
    wxTreeItemId id = event.GetItem();
    auto* nodeData = dynamic_cast<TreeNodeData*>(sidebar->GetItemData(id));

    if (nodeData == nullptr || !nodeData->isEntry) {
        ClearDetails("Folder Selected");
        SetStatusText("Browsing vault categories");
        return;
    }

    selectedEntry = controller->FindEntryByName(nodeData->label);
    showPlainPassword = false;
    UpdateDetails();
}

void VaultView::OnTogglePassword(wxCommandEvent&) {
    if (selectedEntry == nullptr) {
        return;
    }

    showPlainPassword = !showPlainPassword;
    UpdateDetails();
}
