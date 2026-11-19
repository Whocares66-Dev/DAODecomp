// Candidate for 0x00491A40 LockerManager::ShowTransferProgress.

class ProgressBar {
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
    virtual void SetProgress(float value);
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
    virtual void* CreateObject(int size);
};

class CClientExoApp {
public:
    char pad0[0x158];
    GuiSystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class LockerManager {
public:
    static void __stdcall ShowTransferProgress(void* transfer, int unused, unsigned char show);
};

// FUNCTION: 0x00491A40
void __stdcall LockerManager::ShowTransferProgress(void* transfer, int unused, unsigned char show)
{
    if (show == 1) {
        GuiSystem* gui = g_clientExoApp->guiSystem;
        if (gui != 0) {
            char* obj = (char*)gui->CreateObject(0x38);
            if (obj != 0) {
                ProgressBar* bar = (ProgressBar*)(obj + 0x144);
                float v = (float)*(int*)((char*)transfer + 0x28cc) / (float)*(int*)((char*)transfer + 0x28d0);
                bar->SetProgress(v);
            }
        }
    }
}
