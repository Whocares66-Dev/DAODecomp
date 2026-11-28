#include "CCAreaOfEffectObject.h"
#include "CClientExoApp.h"
#include "CGameObjectArray.h"
#include "CCCreature.h"
#include "AIMaster.h"
#include "CCModule.h"

template <> void std::vector<unsigned int>::_Tidy() throw();

extern unsigned int DAT_00B5940C;
extern unsigned char DAT_00B59409;

// FUNCTION: 0x007E5770
CCAreaOfEffectObject::~CCAreaOfEffectObject()
{
    CGameObject *obj;
    this->FreeStateBuffers();
    if (this->attachedToId != DAT_00B5940C)
    {
        CGameObjectArray *objects = g_clientExoApp->objectArray;
        if (objects->GetGameObject(this->attachedToId, reinterpret_cast<int *>(&obj)) == DAT_00B59409)
        {
            CCCreature *p = obj->GetCreature();
            if (p != 0)
            {
                {
                    void *item = reinterpret_cast<void *>(CGameObject_data.Get());
                    reinterpret_cast<ECBase::ECDynArray<void *> *>(&p->ownedAreasOfEffect)->RemoveValue(item);
                }
                {
                    void *item = reinterpret_cast<void *>(CGameObject_data.Get());
                    if (p->attachedIds.size() != 0)
                        reinterpret_cast<ECBase::ECDynArray<void *> *>(&p->attachedIds)->RemoveValue(item);
                }
            }
        }
    }
    this->RemoveFromArea();
    if (this->corners != 0)
    {
        ::operator delete(this->corners);
    }
    g_clientExoApp->aiMaster->ClearAILevel(this);
    CCModule *module = g_clientExoApp->GetModule();
    if (module != 0)
    {
        module->RemoveNamedSlot(&tagText, CGameObject_data.Get());
    }
}
