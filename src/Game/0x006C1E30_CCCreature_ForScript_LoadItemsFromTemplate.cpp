#include <string>
#include "CCItem.h"
#include "CResRef.h"
#include "CResGFF.h"
#include "CExoGFF.h"
#include "ItemLocation.h"
#include "Equipment.h"
#include "Inventory.h"
#include <vector>
#include "CCCreature.h"
#include "SmartData/Attribute.h"
extern "C" void _ReadBarrier();
#pragma intrinsic(_ReadBarrier)

class CAppearance;
// Candidate for 0x006C1E30 CCCreature::ForScript_LoadItemsFromTemplate. Check: python tools/daocheck.py <this file>











// FUNCTION: 0x006C1E30
void CCCreature::ForScript_LoadItemsFromTemplate(void* resref, bool param_2)
{

    CExoGFF* gff = new CExoGFF(CResRef(resref), 0x7eb);

    int loaded = gff->unk5C;
    if (loaded != 0) {
        bool bVar1 = modelBuildAllowed;
        modelBuildAllowed = false;
        std::vector<CCItem*> v(0);
        equipment.Get()->AppendItemsTo(&v);
        for (unsigned int i = 0; i < v.size(); ++i) {
            v[i]->ForScript_DestroyObject(0);
        }
        int inv = param_2;
        if ((unsigned char)inv) {
            std::vector<CCItem*> w(0);
            inventory.Get()->AppendItemsTo(&w);
            for (unsigned int i = 0; i < w.size(); ++i) {
                w[i]->ForScript_DestroyObject(0);
            }
        }
        unsigned int root;
        gff->GetRootStruct(&root);
        LoadEquipItemList(gff, &root, inv);
        modelBuildAllowed = bVar1;
        CAppearance* app = appearance;
        SetAppearance(app, 0, 0, 1);
    }
    delete gff;
}





