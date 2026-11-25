#include "CCPlaceable.h"
#include "ECBase/ECString.h"
#include "ResRef.h"  // verified class header (tools/adopt.py)
#include "CExoGFF.h"  // verified class header (tools/adopt.py)
struct TagRec {
    int pad0[5];
    int field14;
};


// keeps its own CCPlaceable: C2065 'unk1CC' : undeclared identifier

// Keep the conversion temporary and its member address distinct: VC8 then
// preserves both string stack slots and the address calculation for assignment.
struct TemplateText {
    ECBase::ECString value;
    __forceinline TemplateText(const char* text) : value(text) {}
    __forceinline operator const ECBase::ECString&() const { return value; }
};

// FUNCTION: 0x0074BFB0
int CCPlaceable::LoadTemplate(ResRef* resref, bool flag, void* tag)
{
    CExoGFF* gff = new CExoGFF(resref, 0x7fc);
    if (gff->field5c == 0)
    {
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
    wsA = TemplateText(text);
    this->ReadFields(gff, &root, flag ? 9u : 1u);
    delete gff;
    if (tag != 0 && ((TagRec*)tag)->field14 != 0)
    {
        this->SetTag(tag);
    }
    return 1;
}
