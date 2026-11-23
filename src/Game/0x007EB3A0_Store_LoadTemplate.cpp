// Candidate for 0x007EB3A0 Store::LoadTemplate.

#include "ResRef.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#include "CExoGFF.h"  // verified class header (tools/adopt.py)

namespace {

// Keep the converted string at a stack address for the copy assignment.
struct ResourceName {
    explicit ResourceName(const char* text) : value(text) {}
    ECBase::ECString value;
};

}

class Store {
public:
    virtual ~Store();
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
    virtual int ReadFields(void* gff, void* structRef, unsigned int flags);
    int LoadTemplate(void* resref, bool skipItems, int unused);
    int pad0[0x1cc / 4 - 1];
    ECBase::ECString unk1CC;
};

// FUNCTION: 0x007EB3A0
int Store::LoadTemplate(void* resref, bool skipItems, int unused)
{
    CExoGFF* gff = new CExoGFF(resref, 0x803);
    if (gff->field5c == 0) {
        delete gff;
        {
            ECBase::ECString s;
            ((ResRef*)resref)->ToString(&s);
        }
        return 0;
    }
    unsigned int root;
    gff->GetRootStruct(&root);
    const char* text = ((ResRef*)resref)->ToCString();
    unk1CC = ResourceName(text).value;
    this->ReadFields(gff, &root, skipItems ? 9u : 1u);
    delete gff;
    return 1;
}
