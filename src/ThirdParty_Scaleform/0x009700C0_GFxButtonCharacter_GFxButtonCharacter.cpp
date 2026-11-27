// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxButtonCharacter.h"
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxSprite.h"

// FUNCTION: 0x009700C0
GFxButtonCharacter::GFxButtonCharacter(GFxButtonCharacterDef* def, GFxMovieDefImpl* pbindingDefImpl,
                                       GFxASCharacter* parent, GFxResourceId id)
    : GFxASCharacter(pbindingDefImpl, parent, id),
      pDef(def),
      pScale9Grid(0),
      LastMousePos(0),
      MouseState(GFxButtonRecord::Event_MouseUp)
{
    GASSERT(pDef);

    SetScale9Grid(def->GetScale9Grid());
    SetTrackAsMenuFlag(pDef->Menu);

    UPInt r, rcount = pDef->ButtonRecords.size();
    RecordCharacter.resize(rcount);

    for (r = 0; r < rcount; r++)
    {
        const GFxButtonRecord& rec = pDef->ButtonRecords[r];
        GFxCharacterCreateInfo ccinfo = pbindingDefImpl->GetCharacterCreateInfo(rec.CharacterId);
        if (ccinfo.pCharDef)
        {
            const Matrix& mat = pDef->ButtonRecords[r].ButtonMatrix;
            const Cxform& cx = pDef->ButtonRecords[r].ButtonCxform;
            GPtr<GFxCharacter> ch = *ccinfo.pCharDef->CreateCharacterInstance(this, id, ccinfo.pBindDefImpl);
            RecordCharacter[r] = ch;
            ch->SetMatrix(mat);
            ch->SetCxform(cx);
            ch->Restart();
            ch->SetBlendMode(rec.BlendMode);

            GFxCharacter* p = ch->GetParent();
            ch->SetScale9GridExists(false);
            while (p)
            {
                if (p->GetScale9Grid() != 0)
                {
                    ch->SetScale9GridExists(true);
                    ch->PropagateScale9GridExists();
                    break;
                }
                p = p->GetParent();
            }
        }
    }

    pASButtonObj = *new GASButtonObject(GetGC(), this);
    pProto = pASButtonObj->Get__proto__();
}
