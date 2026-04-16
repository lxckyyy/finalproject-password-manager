#include "storage/VaultStorage.h"

#include <filesystem>
#include <fstream>
#include <sstream>

namespace {
const char* kSeparator = "|";
}

VaultStorage::VaultStorage(const std::string& filePath)
    : path(filePath) {}

std::vector<PasswordEntry> VaultStorage::LoadEntries() const {
    std::vector<PasswordEntry> entries;
    std::ifstream input(path);

    if (!input.is_open()) {
        return entries;
    }

    std::string line;
    while (std::getline(input, line)) {
        if (line.empty()) {
            continue;
        }

        std::stringstream stream(line);
        std::vector<std::string> parts;
        std::string part;

        while (std::getline(stream, part, kSeparator[0])) {
            parts.push_back(part);
        }

        if (parts.size() != 6) {
            continue;
        }

        entries.push_back(PasswordEntry(
            parts[0],
            parts[1],
            parts[2],
            parts[3],
            parts[4],
            parts[5]));
    }

    return entries;
}

bool VaultStorage::SaveEntries(const std::vector<PasswordEntry>& entries) const {
    std::filesystem::path filePath(path);
    if (filePath.has_parent_path()) {
        std::filesystem::create_directories(filePath.parent_path());
    }

    std::ofstream output(path, std::ios::trunc);
    if (!output.is_open()) {
        return false;
    }

    for (const auto& entry : entries) {
        output << entry.GetCategory().ToStdString() << kSeparator
               << entry.GetDisplayName().ToStdString() << kSeparator
               << entry.GetUsername().ToStdString() << kSeparator
               << entry.GetEncryptedPassword().ToStdString() << kSeparator
               << entry.GetWebsite().ToStdString() << kSeparator
               << entry.GetNotes().ToStdString() << "\n";
    }

    return true;
}
