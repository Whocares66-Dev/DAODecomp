#include "ECBase/ECString.h"

class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void* vf10();
    int pad0[(0xB8 - 0x4) / 4 - 0];
    ECBase::ECString tagText;
    int pad1[(0x7D4 - 0xD4) / 4];
    unsigned char unk7D4;
    void SetTag(void* tagWstring);
};

// FUNCTION: 0x00696590
void CCObject::SetTag(void* tagWstring)
{
    void* pvVar2 = vf10();
    bool bVar1 = ((ECBase::ECString*)tagWstring)->operator==(L"player");
    if (!bVar1 || (pvVar2 != 0 && ((CCObject*)pvVar2)->unk7D4 == 1)) {
        ECBase::ECString& (ECBase::ECString::*copy)(const ECBase::ECString&) = &ECBase::ECString::operator=;
        (tagText.*copy)(*(ECBase::ECString*)tagWstring);
    }
}



