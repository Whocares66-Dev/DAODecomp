namespace GUI {
class GUILogin {
public:
    void SetTOSText(void* text);
    char pad0[0x308];
    unsigned char field308;
};

class DragonAgeGUISystem {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void CloseScene(int sceneId);
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual GUILogin* vf60(int id);
    void HideAndUnstack(int sceneId);
};
}

namespace std {
template<class T> class vector {
public:
    void push_back(const T& v);
    int pad[4];
};
}

class CClientExoApp {
public:
    char pad0[0x158];
    GUI::DragonAgeGUISystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class OnlineFeatures {
public:
    void OnTermsOfServiceReceived(void* text);
private:
    char pad0[0x11c];
    std::vector<unsigned int> unk11C;
};

// FUNCTION: 0x00486930
void OnlineFeatures::OnTermsOfServiceReceived(void* text)
{
    if (g_clientExoApp != 0) {
        GUI::DragonAgeGUISystem* gui = g_clientExoApp->guiSystem;
        if (gui != 0) {
            gui->HideAndUnstack(0x27);
            GUI::GUILogin* login = g_clientExoApp->guiSystem->vf60(0x27);
            if (login != 0) {
                login->SetTOSText(text);
                if (login->field308 != 0) {
                    unk11C.push_back(0x33);
                    return;
                }
                gui->CloseScene(0x31);
                unk11C.push_back(0x35);
            }
        }
    }
}
