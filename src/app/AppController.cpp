#include "app/AppController.h"

#include "ui/VaultView.h"
#include "utils/Validator.h"

AppController::AppController()
    : cryptoManager(std::make_unique<CryptoManager>()),
      vaultStorage("data/vault.dat"),
      masterPassword("JhoeVault2024") {
    LoadInitialData();
}

wxFrame* AppController::CreateMainWindow() {
    return new VaultView(this);
}

bool AppController::ValidateMasterPassword(const wxString& password) const {
    return password == masterPassword;
}

wxString AppController::GetMasterPasswordHint() const {
    return "Use the master password set in AppController.";
}

const std::vector<PasswordEntry>& AppController::GetEntries() const {
    return entries;
}

const PasswordEntry* AppController::FindEntryByName(const wxString& name) const {
    for (const auto& entry : entries) {
        if (entry.GetDisplayName() == name) {
            return &entry;
        }
    }
    return nullptr;
}

std::vector<wxString> AppController::GetCategories() const {
    std::vector<wxString> categories;

    for (const auto& entry : entries) {
        bool exists = false;
        for (const auto& category : categories) {
            if (category == entry.GetCategory()) {
                exists = true;
                break;
            }
        }

        if (!exists) {
            categories.push_back(entry.GetCategory());
        }
    }

    return categories;
}

std::vector<const PasswordEntry*> AppController::GetEntriesByCategory(const wxString& category) const {
    std::vector<const PasswordEntry*> matches;

    for (const auto& entry : entries) {
        if (entry.GetCategory() == category) {
            matches.push_back(&entry);
        }
    }

    return matches;
}

wxString AppController::EncryptPassword(const wxString& rawPassword) const {
    return cryptoManager->Encrypt(rawPassword);
}

wxString AppController::DecryptPassword(const wxString& encryptedPassword) const {
    return cryptoManager->Decrypt(encryptedPassword);
}

wxString AppController::GetCipherName() const {
    return cryptoManager->GetCipherName();
}

bool AppController::AddEntry(const PasswordEntry& entry) {
    if (!Validator::IsNotEmpty(entry.GetDisplayName()) ||
        !Validator::IsNotEmpty(entry.GetUsername()) ||
        !Validator::IsNotEmpty(entry.GetWebsite())) {
        return false;
    }

    entries.push_back(entry);
    SaveVault();
    return true;
}

void AppController::LoadInitialData() {
    entries = vaultStorage.LoadEntries();

    if (!entries.empty()) {
        return;
    }

    entries.push_back(PasswordEntry(
        "Social Media",
        "Instagram",
        "Joe.Alexander",
        EncryptPassword("JoeInsta2024"),
        "instagram.com",
        "Personal account used for class portfolio posts."));

    entries.push_back(PasswordEntry(
        "Social Media",
        "LinkedIn",
        "Jhoe.Quilumba",
        EncryptPassword("JhoeLinkedIn99"),
        "linkedin.com",
        "Professional profile for internships and networking."));

    entries.push_back(PasswordEntry(
        "Finances",
        "Chase Bank",
        "Jhoe.Quilumba",
        EncryptPassword("JhoeChase2024"),
        "chase.com",
        "Check statements every Friday after class."));

    entries.push_back(PasswordEntry(
        "University Portal",
        "Canvas / Blackboard",
        "Jhoe.Quilumba",
        EncryptPassword("JhoeCanvas2024"),
        "canvas.instructure.com",
        "Stores course submissions and assignment deadlines."));

    SaveVault();
}

void AppController::SaveVault() const {
    vaultStorage.SaveEntries(entries);
}
