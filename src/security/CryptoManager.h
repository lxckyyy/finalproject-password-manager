#pragma once

#include <memory>
#include <string>

#include <wx/string.h>

class Cipher {
public:
    virtual ~Cipher() = default;
    virtual std::string Encrypt(const std::string& data) const = 0;
    virtual std::string Decrypt(const std::string& data) const = 0;
    virtual wxString GetCipherName() const = 0;
};

class SimpleShiftCipher : public Cipher {
public:
    std::string Encrypt(const std::string& data) const override;
    std::string Decrypt(const std::string& data) const override;
    wxString GetCipherName() const override;
};

class CryptoManager {
public:
    CryptoManager();

    wxString Encrypt(const wxString& rawPassword) const;
    wxString Decrypt(const wxString& encryptedPassword) const;
    wxString GetCipherName() const;

private:
    std::unique_ptr<Cipher> cipher;
};
