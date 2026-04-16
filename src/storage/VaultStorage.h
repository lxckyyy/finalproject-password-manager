#pragma once

#include <string>
#include <vector>

#include "models/PasswordEntry.h"

class VaultStorage {
public:
    explicit VaultStorage(const std::string& filePath);

    std::vector<PasswordEntry> LoadEntries() const;
    bool SaveEntries(const std::vector<PasswordEntry>& entries) const;

private:
    std::string path;
};
