#include "ECBase/ECString.h"
// Candidate for 0x00479530 OnlineFeatures::ClearSavedLogin. Check: python tools/daocheck.py <this file>



class ClientOptionsSub {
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
    virtual void vf54(ECBase::ECString* out);
};

class CClientOptions {
public:
    char pad0[0x208];
    ClientOptionsSub sub208;
};

extern CClientOptions* g_ClientOptions;
extern ECBase::ECString g_emptyString;

class OnlineFeatures {
public:
    void ClearSavedLogin();
    void SetCurrentAccountName(const ECBase::ECString& name);
private:
    char pad0[0xE4];
    unsigned char unkE4;
    char pad1[0xE8 - 0xE5];
    unsigned int unkE8;
};

// FUNCTION: 0x00479530
void OnlineFeatures::ClearSavedLogin()
{
    if (unkE8 == 0 && unkE4 == 0) {
        {
            ECBase::ECString name(L"");
            g_ClientOptions->sub208.vf54(&name);
        }
        {
            ECBase::ECString empty(g_emptyString);
            SetCurrentAccountName(empty);
        }
    }
}
