#include <wx/wx.h>
#include "ui/MainFrame.h"

class BloodBridgeApp : public wxApp {
public:
    bool OnInit() override {
        auto* frame = new MainFrame();
        frame->Show(true);
        return true;
    }
};

wxIMPLEMENT_APP(BloodBridgeApp);