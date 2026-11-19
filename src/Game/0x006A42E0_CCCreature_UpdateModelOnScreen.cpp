// Candidate for 0x006A42E0 CCCreature::UpdateModelOnScreen. Check: python tools/daocheck.py <this file>

class ModelObject {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual unsigned int GetFlags();
};

class CAppearance {
public:
    char pad0[0x58];
    unsigned short appearanceType;  // 0x58
};

class CCObject {
public:
    void* GetModelObject();
};

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCCreature : public CCObject {
public:
    char pad0[0x7B0];
    CAppearance* appearance;        // 0x7B0
    char pad1[0xA08 - 0x7B4];
    int selectionVfxHandle;         // 0xA08
    char pad2[0xCFC - 0xA0C];
    unsigned char modelOnScreen;    // 0xCFC

    void UpdateModelOnScreen();
};

// FUNCTION: 0x006A42E0
void CCCreature::UpdateModelOnScreen()
{
    modelOnScreen = 0;
    ModelObject* model = (ModelObject*)GetModelObject();
    if (model == 0)
    {
        return;
    }
    if ((model->GetFlags() & 0x20) == 0)
    {
        CAppearance* app = appearance;
        if (app == 0 || app->appearanceType != 0xe)
        {
            int handle = selectionVfxHandle;
            if (handle == -1)
            {
                return;
            }
            CCObject* obj = (CCObject*)g_clientExoApp->GetObjectById(handle);
            if (obj == 0)
            {
                return;
            }
            ModelObject* m2 = (ModelObject*)obj->GetModelObject();
            if (m2 == 0)
            {
                return;
            }
            if ((m2->GetFlags() & 0x20) == 0)
            {
                return;
            }
        }
    }
    modelOnScreen = 1;
}
