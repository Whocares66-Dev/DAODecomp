// Candidate for 0x005E61A0 GUI::HandleMessage_DisplayInformationDialogMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "DisplayInformationDialogMessage.h"  // verified class header (tools/adopt.py)
class GUI {
public:
    void ShowDialogBoxOk(unsigned int tab);
    bool HandleMessage_DisplayInformationDialogMessage(DisplayInformationDialogMessage* msg);
};

// FUNCTION: 0x004B3C90
bool GUI::HandleMessage_DisplayInformationDialogMessage(DisplayInformationDialogMessage* msg)
{
    ShowDialogBoxOk(msg->field4);
    return true;
}

