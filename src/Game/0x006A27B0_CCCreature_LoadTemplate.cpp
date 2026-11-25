#include "CCCreature.h"
#include "ResRef.h"
#include "CExoGFF.h"

// FUNCTION: 0x006A27B0
int CCCreature::LoadTemplate(void* resref, bool flag, void* tag)
{
    CExoGFF* gff = new CExoGFF(resref, 0x7eb);
    if (gff->unk5C == 0)
    {
        delete gff;
        {
            ECBase::ECString s(((ResRef*)resref)->ToCString());
        }
        return 0;
    }
    unsigned int root;
    gff->GetRootStruct(&root);
    this->ReadFields(gff, &root, flag ? 9u : 1u);
    const char* text = ((ResRef*)resref)->ToCString();
    {
        ECBase::ECString converted(text);
        wsA = converted;
    }
    if (tag != 0 && static_cast<ECBase::ECString*>(tag)->size() != 0)
    {
        this->SetTag(tag);
    }
    delete gff;
    return 1;
}