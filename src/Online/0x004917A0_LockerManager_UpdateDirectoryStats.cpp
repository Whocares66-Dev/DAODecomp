// Candidate for 0x004917A0 LockerManager::UpdateDirectoryStats.

namespace std {
class wstring {
public:
    int hdr[3];
    wchar_t buf[8];
    wstring(const char* text);
    ~wstring();
};
}

class ScriptBackend {
public:
    int ForScript_StringToInt();
};

int FUN_00A1D9B0(int v);

namespace GUI {
class GUICommunityFeatures {
public:
    void UpdateAchievementText();
};
}

class GUISystem {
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
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual GUI::GUICommunityFeatures* MakeCommunityFeatures(int size);
};

class CClientExoApp {
public:
    char pad0[0x158];
    GUISystem* guiSystem;
};
extern CClientExoApp* g_clientExoApp;

class LockerManager {
public:
    char pad0[0x2934];
    int unk2934;
    int unk2938;
    int unk293c;
    int unk2940;
    int unk2944;
    int unk2948;
    int unk294c;
    int unk2950;
    int unk2954;
    int unk2958;
    int unk295c;

    void UpdateDirectoryStats(void* event);
};

// FUNCTION: 0x004917A0
void LockerManager::UpdateDirectoryStats(void* event)
{
    char* obj = (char*)FUN_00A1D9B0(*(int*)event);
    int i = 0;
    if (obj != 0) {
        unk2940 = *(int*)(obj + 0x60);
        unk293c = *(int*)(obj + 0x64);
        unk2934 = *(int*)(obj + 0x6c);
        unk2938 = *(int*)(obj + 0x68);
        if (*(int*)(obj + 0x60) > 0) {
            unk2944 = 0;
            unk294c = 0;
            unk2954 = 0;
            unk295c = 0;
            if (*(int*)(obj + 0x60) > 0) {
                char* text = obj + 0x1b0;
                do {
                    {
                        std::wstring s(text);
                        switch (((ScriptBackend*)&s)->ForScript_StringToInt()) {
                        case 1:
                        case 2:
                            unk294c = unk294c + 1;
                            break;
                        case 3:
                        case 4:
                        case 5:
                        case 6:
                        case 7:
                            unk2944 = unk2944 + 1;
                            break;
                        default:
                            unk295c = unk295c + 1;
                        }
                    }
                    i = i + 1;
                    text += 0x194;
                } while (i < *(int*)(obj + 0x60));
            }
        }
        CClientExoApp* app = g_clientExoApp;
        GUISystem* gs = app->guiSystem;
        if (gs != 0) {
            GUI::GUICommunityFeatures* f = gs->MakeCommunityFeatures(0x38);
            if (f != 0) {
                f->UpdateAchievementText();
            }
        }
    }
}
