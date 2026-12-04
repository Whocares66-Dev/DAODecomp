#include <windows.h>
#include "ItemTemplate.h"
#include "CRules.h"
#include "CExoGFF.h"
#include "LocString.h"
#include "ECBase/ECString.h"

using ECBase::ECString;

extern CRules *g_rules;

// The member-wise LocString copy the original inlines (not the implicit
// operator=, which would also copy the padding bytes).
static inline void AssignTemplateLocString(LocString &d, const LocString &s)
{
    d.resolved = s.resolved;
    d.stringId = s.stringId;
    d.text = s.text;
    d.tlkFlag = s.tlkFlag;
    d.hasText = s.hasText;
    d.isLiteral = s.isLiteral;
}

// From src/Game/0x007532E0_ItemTemplate_ReadDisplay.cpp
// FUNCTION: 0x007532E0
void __cdecl ItemTemplate::ReadDisplay(const CResRef &resourceName, ECString *name, ECString *icon,
                                       ECString *description, int *abilityId)
{
    ECString *p3 = icon;
    ECString *p4 = description;
    ECString *p2 = name;
    int *p5 = abilityId;
    CResGFF *self = new CExoGFF((void *)&resourceName, 0x7e9);
    if (self->loaded == 0 ? 0 : self->loaded)
    {
        unsigned int root;
        self->GetRootStruct(&root);
        int success = 0;
        // the empty char array gives the frame its /GS cookie
        struct IconString : ECString
        {
            char gsBuffer[0];
        } iconText;
        iconText.ECString::operator=(self->ReadFieldCExoString(&root, "Icon", &success, iconText));
        if (success == 0 || iconText.size() == 0)
        {
            unsigned int v = self->ReadFieldINT(&root, "BaseItem", &success, 0);
            g_rules->GetString(6, v, 0xa980657e, &iconText);
        }
        else
        {
            unsigned int idx = iconText.rfind(L'.');
            iconText.ECString::operator=(iconText.Left(idx));
        }
        p3->operator=(iconText);

        LocString ls;
        AssignTemplateLocString(ls, self->ReadFieldCExoLocString(&root, "LocalizedName", &success, ls));
        if (success != 0)
        {
            p2->operator=(*ls.GetText());
        }

        LocString ld;
        AssignTemplateLocString(ld, self->ReadFieldCExoLocString(&root, "Description", &success, ld));
        if (success != 0)
        {
            p4->operator=(*ld.GetText());
        }

        int id = self->ReadFieldINT(&root, "AbilityID", &success, 0);
        if (success != 0)
        {
            *p5 = id;
        }
    }
    delete self;
}
