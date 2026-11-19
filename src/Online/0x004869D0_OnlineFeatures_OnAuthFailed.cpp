// Candidate for 0x004869D0 OnlineFeatures::OnAuthFailed.

namespace GUI {
class GUILogin {
public:
    void ShowErrorResult(int a, int b, int c);
};
}

class GuiSystem {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual GUI::GUILogin* GetDialog(int id);
};

class CClientExoApp {
public:
    char pad0[0x158];
    GuiSystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class SubA {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54(int x);
};

namespace std {
template<class T> class vector {
public:
    int pad[4];
    void push_back(const T& v);
};
}

namespace Gff4 {
class File {
public:
    void GetRootRef(void* out);
};
}

class OnlineFeatures {
public:
    void OnAuthFailed(int a, int b, unsigned int c);
    void RemoveCurrentAccountProfile();
    unsigned char LoadProfile(void* root, void* name, unsigned char useDefault);
private:
    char pad0[0x74];
    SubA subA;
    char pad1[0xE3 - 0x78];
    unsigned char unkE3;
    char pad2[0x11C - 0xE4];
    std::vector<unsigned int> unk11C;
    char pad3[0x6C3C - 0x12C];
    int unk6C3C;
    char pad4[0x6C6C - 0x6C40];
    int unk6C6C;
    char pad5[0x6F10 - 0x6C70];
    Gff4::File* file6F10;
};

// FUNCTION: 0x004869D0
void OnlineFeatures::OnAuthFailed(int a, int b, unsigned int c)
{
    subA.v54(0);
    if (g_clientExoApp != 0) {
        GuiSystem* gs = g_clientExoApp->guiSystem;
        if (gs != 0) {
            GUI::GUILogin* login = gs->GetDialog(0x27);
            if (login != 0) {
                login->ShowErrorResult(a, b, c);
            }
        }
    }
    if (unkE3 != 0) {
        unkE3 = 0;
        c = 0x27;
        unk11C.push_back(c);
    }
    if (unk6C6C != 0) {
        RemoveCurrentAccountProfile();
        int ref[3];
        file6F10->GetRootRef(&ref[0]);
        if (ref[0] != 0) {
            LoadProfile(&ref[0], &unk6C3C, 1);
        }
    }
}
