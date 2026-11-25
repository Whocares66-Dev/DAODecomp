// Candidate for 0x0072B550 GUI::GUIPartyPicker::Close.

class CClientExoApp {
public:
    void SetPaused(unsigned int paused, int unk);
};

extern CClientExoApp* g_clientExoApp;

#include "GUI/GUIScene.h"
namespace GUI {


class GUIPartyPicker : public GUIScene {
public:
    unsigned char paused;
    void Close();
};
}

// FUNCTION: 0x0072B550
void GUI::GUIPartyPicker::Close()
{
    GUI::GUIScene::Close();
    g_clientExoApp->SetPaused(paused, 0);
}
