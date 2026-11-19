// Candidate for 0x0072DFB0 GUI::GUISaveLoad::Close. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class SaveLoadProxy {
public:
    void SetMode(int mode);
};

class ClientExoApp {
public:
    int pad0[0x54];
    SaveLoadProxy* saveLoadProxy;
};

extern ClientExoApp* g_clientExoApp;

namespace GUI {
class GUIScene {
public:
    virtual void Close();
};

class GUISaveLoad : public GUIScene {
public:
    virtual void Close();
};
}

// FUNCTION: 0x0072DFB0
void GUI::GUISaveLoad::Close()
{
    GUI::GUIScene::Close();
    g_clientExoApp->saveLoadProxy->SetMode(0);
}
