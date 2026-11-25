// Candidate for 0x0069D790 CCPlayer::LoadCreatureFromTemplate.
#include "CCCreature.h"
#include "CCPlayer.h"
#include "ResRef.h"
#include "ECBase/ECString.h"
#include "CExoGFF.h"

// FUNCTION: 0x0069D790
unsigned int CCPlayer::LoadCreatureFromTemplate(void* templateName, CCCreature* cr, void* gffStruct, int flag)
{

    CExoGFF* reader = 0;
    unsigned int root;
    if (cr == 0) {
        return 0xf917;
    }
    {
        reader = new CExoGFF(templateName, 0x7eb);
        if (reader != 0) {
            if (reader->field5c != 0) {

                reader->GetRootStruct(&root);
                int loaded = cr->Load(reader, &root, (Gff4::BlockRef *)(gffStruct), flag);
                if (!loaded) { delete reader; return 0xf917; }
                {
                    delete reader;
                    ResRef* name = (ResRef*)templateName;
                    char* text = name->ToCString();
                    ECBase::ECString tmp(text);
                    cr->wsA = tmp;
                    cr->RestoreState();
                    ECBase::ECString result;
                    void* data = const_cast<wchar_t*>(tmp.c_str());
                    ECBase::ECString::Format(&result, L"(%u)%ls", cr->CGameObject_data.Get(), data);
                    return 0;
                }
            }
            delete reader;
        }
    }
    return 0xf917;
}







