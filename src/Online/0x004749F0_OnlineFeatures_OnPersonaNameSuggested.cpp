// Candidate for 0x004749F0 OnlineFeatures::OnPersonaNameSuggested.

class FeslText {
public:
    char buf[0x40];
    FeslText(char* s);
};

class WStr {
public:
    int pad0[3];
    ~WStr();
};

class FeslSource {
public:
    virtual void vf00();
    virtual char* vf04(int a, int b, int c, int d);
};

class FeslManager {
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
    virtual void vf54(WStr* out);
};

void* FUN_0041E260();

class OnlineFeatures {
public:
    void OnPersonaNameSuggested(void* a, void* b);
};

// FUNCTION: 0x004749F0
void OnlineFeatures::OnPersonaNameSuggested(void* a, void* b)
{
    FeslSource* src = (FeslSource*)a;
    FeslText text(src->vf04(0, 1, 0, 0));
    WStr out;
    FeslManager* mgr = (FeslManager*)FUN_0041E260();
    mgr->vf54(&out);
}
