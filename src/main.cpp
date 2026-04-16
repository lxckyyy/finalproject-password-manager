#include <wx/wx.h>

#include "app/AppController.h"
#include "ui/LoginView.h"

class MyApp : public wxApp {
public:
    bool OnInit() override {
        controller = std::make_unique<AppController>();

        while (true) {
            LoginView loginDialog(nullptr);
            int result = loginDialog.ShowModal();

            if (result != wxID_OK) {
                return false;
            }

            if (controller->ValidateMasterPassword(loginDialog.GetMasterPassword())) {
                break;
            }

            wxMessageBox(
                "Incorrect master password. Please try again.",
                "Access Denied",
                wxOK | wxICON_ERROR);
        }

        wxFrame* frame = controller->CreateMainWindow();
        frame->Show(true);
        return true;
    }

private:
    std::unique_ptr<AppController> controller;
};

wxIMPLEMENT_APP(MyApp);
