#include "ECBase/ECString.h"
// Candidate for 0x00474CE0 OnlineFeatures::GetOnlineToken.



extern ECBase::ECString g_emptyString;
void* FUN_0041E260();

class TokenProvider {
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
    virtual void vf60();
    virtual void vf64();
    virtual const char* vf68();
};

class OnlineFeatures {
public:
    ECBase::ECString GetOnlineToken();
private:
    char pad0[0xDC];
    unsigned char unkDC;
    unsigned char unkDD;
};

// FUNCTION: 0x00474CE0
ECBase::ECString OnlineFeatures::GetOnlineToken()
{
    ECBase::ECString tok(L"");
    if (unkDD == 0) {
        return g_emptyString;
    }
    TokenProvider* p = (TokenProvider*)FUN_0041E260();
    tok = ECBase::ECString(p->vf68());
    return tok;
}
