#pragma once

#include <wx/string.h>

class Validator {
public:
    static bool IsNotEmpty(const wxString& value);
    static bool IsStrongEnough(const wxString& password);
};
