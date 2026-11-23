#define DAO_ADOPT_AREA_LOAD_TYPES
#define DAO_WSTRING_CONCAT_OPERATIONS
#include "ResRef.h"  // verified class header (tools/adopt.py)
#include "CExoGFF.h"  // verified class header (tools/adopt.py)

class CCTrigger {
public:
    virtual ~CCTrigger();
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
    virtual int ReadFields(CResGFF* gff, unsigned int* structHandle, unsigned int flags);
    int pad0[(0x1cc - 4) / 4];
    std::wstring unk1CC;
    int LoadTemplate(void* templateStruct, bool flag, int unused);
};

// FUNCTION: 0x00799C80
int CCTrigger::LoadTemplate(void* templateStruct, bool flag, int unused)
{
    unsigned int root;
    CExoGFF* gff = new CExoGFF(templateStruct, 0x7f0);
    if (gff->field5c == 0)
    {
        delete gff;
        std::wstring msg;
        std::wstring name;
        ((ResRef*)templateStruct)->ToString(&name);
        ECBase::ECString::Format(&msg, (unsigned short*)L"Trigger template %s doesn't exist.\n", name.c_str());
        return 0;
    }
    gff->GetRootStruct(&root);
    unk1CC = ((ResRef*)templateStruct)->ToCString();
    this->ReadFields(gff, &root, flag ? 9u : 1u);
    delete gff;
    return 1;
}
