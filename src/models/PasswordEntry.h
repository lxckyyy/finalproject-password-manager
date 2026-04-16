#pragma once

#include <wx/string.h>

class VaultItem {
public:
    VaultItem(const wxString& itemCategory, const wxString& itemName);
    virtual ~VaultItem() = default;

    virtual wxString GetDisplayName() const = 0;
    virtual wxString GetCategory() const;

protected:
    wxString category;
    wxString accountName;
};

class PasswordEntry : public VaultItem {
public:
    PasswordEntry();
    PasswordEntry(const wxString& itemCategory,
                  const wxString& itemName,
                  const wxString& itemUsername,
                  const wxString& encryptedPassword,
                  const wxString& itemWebsite,
                  const wxString& itemNotes);

    wxString GetDisplayName() const override;
    wxString GetUsername() const;
    wxString GetWebsite() const;
    wxString GetEncryptedPassword() const;
    wxString GetNotes() const;
    wxString GetMaskedPassword() const;

private:
    wxString username;
    wxString website;
    wxString encryptedPassword;
    wxString notes;
};
