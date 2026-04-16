#pragma once

#include <memory>

#include <wx/wx.h>

#include "models/PasswordEntry.h"
#include "security/CryptoManager.h"
#include "storage/VaultStorage.h"

class AppController {
public:
    AppController();

    wxFrame* CreateMainWindow();
    bool ValidateMasterPassword(const wxString& password) const;
    wxString GetMasterPasswordHint() const;

    const std::vector<PasswordEntry>& GetEntries() const;
    const PasswordEntry* FindEntryByName(const wxString& name) const;
    std::vector<wxString> GetCategories() const;
    std::vector<const PasswordEntry*> GetEntriesByCategory(const wxString& category) const;

    wxString EncryptPassword(const wxString& rawPassword) const;
    wxString DecryptPassword(const wxString& encryptedPassword) const;
    wxString GetCipherName() const;

    bool AddEntry(const PasswordEntry& entry);

private:
    void LoadInitialData();
    void SaveVault() const;

    std::unique_ptr<CryptoManager> cryptoManager;
    VaultStorage vaultStorage;
    std::vector<PasswordEntry> entries;
    wxString masterPassword;
};
