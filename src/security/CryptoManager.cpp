#include "security/CryptoManager.h"

std::string SimpleShiftCipher::Encrypt(const std::string& data) const {
    std::string encrypted = data;
    for (char& c : encrypted) {
        c += 2;
    }
    return encrypted;
}

std::string SimpleShiftCipher::Decrypt(const std::string& data) const {
    std::string decrypted = data;
    for (char& c : decrypted) {
        c -= 2;
    }
    return decrypted;
}

wxString SimpleShiftCipher::GetCipherName() const {
    return "Simple Shift Cipher";
}

CryptoManager::CryptoManager()
    : cipher(std::make_unique<SimpleShiftCipher>()) {}

wxString CryptoManager::Encrypt(const wxString& rawPassword) const {
    return cipher->Encrypt(rawPassword.ToStdString());
}

wxString CryptoManager::Decrypt(const wxString& encryptedPassword) const {
    return cipher->Decrypt(encryptedPassword.ToStdString());
}

wxString CryptoManager::GetCipherName() const {
    return cipher->GetCipherName();
}
