#include "models/PasswordEntry.h"

VaultItem::VaultItem(const wxString& itemCategory, const wxString& itemName)
    : category(itemCategory), accountName(itemName) {}

wxString VaultItem::GetCategory() const {
    return category;
}

PasswordEntry::PasswordEntry()
    : VaultItem("", "") {}

PasswordEntry::PasswordEntry(const wxString& itemCategory,
                             const wxString& itemName,
                             const wxString& itemUsername,
                             const wxString& itemEncryptedPassword,
                             const wxString& itemWebsite,
                             const wxString& itemNotes)
    : VaultItem(itemCategory, itemName),
      username(itemUsername),
      website(itemWebsite),
      encryptedPassword(itemEncryptedPassword),
      notes(itemNotes) {}

wxString PasswordEntry::GetDisplayName() const {
    return accountName;
}

wxString PasswordEntry::GetUsername() const {
    return username;
}

wxString PasswordEntry::GetWebsite() const {
    return website;
}

wxString PasswordEntry::GetEncryptedPassword() const {
    return encryptedPassword;
}

wxString PasswordEntry::GetNotes() const {
    return notes;
}

wxString PasswordEntry::GetMaskedPassword() const {
    return "************";
}
