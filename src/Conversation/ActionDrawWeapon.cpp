#include "EC/Cutscene/Actor/ActionDrawWeapon.h"
#include "Gff4/StructReader.h"

#include "AnimBaseWield.h"
#include "ProjectileCache.h"
#include "CRules.h"

// From
// src/Conversation/0x007CFDB0_EC_Cutscene_Actor_ActionDrawWeapon_AttachSlot.cpp
// FUNCTION: 0x007CFDB0
void EC::Cutscene::Actor::ActionDrawWeapon::AttachSlot(unsigned int slot, unsigned int columnHash)
{
    unsigned int local8;
    AnimBaseWield *w = 0;
    AnimBase *inptr = static_cast<AnimBase *>(actor->GetEntity());
    if (inptr != 0 && (inptr->flags & 2) != 0)
    {
        w = dynamic_cast<AnimBaseWield *>(inptr);
        if (w != 0)
        {
            CAppearance *app = actor->GetAppearanceRecord();
            if (app != 0)
            {
                unsigned int base = app->GetSlotBaseItem((unsigned char)slot);
                local8 = 0xffffffff;
                bool ok = g_rules->GetInt(6, base, columnHash, (int *)&local8);
                if (ok)
                {
                    unsigned char gender = app->gender;
                    unsigned short appType = app->appearanceType;
                    unsigned int base0 = app->GetSlotBaseItem(0);
                    w->AttachWeaponToNode(slot & 0xff, local8, appType, gender, base0, base);
                }
            }
        }
    }
}

// From
// src/Conversation/0x007D1210_EC_Cutscene_Actor_ActionDrawWeapon_Update.cpp
// FUNCTION: 0x007D1210
void EC::Cutscene::Actor::ActionDrawWeapon::Update(float dt, float tLocal)
{
    if (unk28)
    {
        AttachSlot(3, 0x48859b70);
    }
    else
    {
        AttachSlot(3, 0x7083f7d4);
    }
    if (unk29)
    {
        AttachSlot(4, 0x9cc4a4af);
    }
    else
    {
        AttachSlot(4, 0xa4c2c80b);
    }
}

// From src/Conversation/0x007D1260_EC_Cutscene_Actor_ActionDrawWeapon_Reset.cpp
// FUNCTION: 0x007D1260
void EC::Cutscene::Actor::ActionDrawWeapon::Reset()
{
    AttachSlot(3, 0x7083f7d4);
    AttachSlot(4, 0xa4c2c80b);
}

// From
// src/Conversation/0x007DCE50_EC_Cutscene_Actor_ActionDrawWeapon_ActionDrawWeapon.cpp
// FUNCTION: 0x007DCE50
EC::Cutscene::Actor::ActionDrawWeapon::ActionDrawWeapon(void *gffStruct, void *actor)
    : Action(static_cast<Gff4::StructReader *>(gffStruct), static_cast<Actor *>(actor))
{
    struct View
    {
        int v[4];
    } view;
    Gff4::StructReader *reader = (Gff4::StructReader *)gffStruct;
    unsigned char def = 0;
    void *f1 = ((Gff4::TemplateView *)reader->GetTemplateView(&view))->FindFieldById(0x1662);
    unsigned char a = reader->ReadByte(f1, &def);
    unk28 = a != 0;
    def = 0;
    void *f2 = ((Gff4::TemplateView *)reader->GetTemplateView(&view))->FindFieldById(0x1663);
    unsigned char b = reader->ReadByte(f2, &def);
    unk29 = b != 0;
}
