namespace GUI {
class GUILogin;
}

void* operator_new(unsigned int size);
void operator_delete(void* p);

class Stub {
public:
    unsigned int GetDword_0x20();
};

class Response {
public:
    char pad0[0xc];
    char* body;
    unsigned char FUN_0041FDE0(const char* name, char* out, int size);
};

class GuiSystem {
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
    virtual GUI::GUILogin* vf60(int id);
};

class ClientExoApp {
public:
    char pad0[0x158];
    GuiSystem* guiSystem;
};

extern ClientExoApp* g_clientExoApp;

namespace GUI {
class GUILogin {
public:
    void SetTOSText(void* text);
};
}

class OnlineFeatures {
public:
    void OnTermsOfServiceDownloaded(void* response, int a);
    void SaveTermsOfService(void* text);
};

// FUNCTION: 0x00478AE0
void OnlineFeatures::OnTermsOfServiceDownloaded(void* response, int a)
{
    char local_24[32];
    if (response != 0) {
        if (((Stub*)response)->GetDword_0x20() == 0) {
            Response* volatile local_28;
            unsigned char cVar2 = ((Response*)response)->FUN_0041FDE0("version", local_24, (local_28 = (Response*)response, 0x20));
            if (cVar2 == 0) {
                local_24[0] = 0;
            }
            char* pcVar4 = local_28->body;
            char* pcVar1 = pcVar4 + 1;
            char c;
            do {
                c = *pcVar4;
                pcVar4 = pcVar4 + 1;
            } while (c != 0);
            int len = (int)pcVar4 - (int)pcVar1;
            char* text = (char*)operator_new(len + 1);
            local_28->FUN_0041FDE0("tos", text, len);
            text[len] = 0;
            GUI::GUILogin* login = g_clientExoApp->guiSystem->vf60(0x27);
            if (login != 0) {
                login->SetTOSText(text);
                SaveTermsOfService(text);
            }
            if (text != 0) {
                operator_delete(text);
            }
        }
    }
}
