#include "utils/Validator.h"

bool Validator::IsNotEmpty(const wxString& value) {
    wxString trimmed = value;
    return !trimmed.Trim(true).Trim(false).IsEmpty();
}

bool Validator::IsStrongEnough(const wxString& password) {
    return password.length() >= 8;
}
