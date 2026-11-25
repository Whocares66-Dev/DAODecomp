// Candidate for 0x006A42E0 CCCreature::UpdateModelOnScreen. Check: python tools/daocheck.py <this file>

#include "CCCreature.h"
#include "CAppearance.h"
#include "CClientExoApp.h"
#include "Graphics/IBaseObject.h"

// FUNCTION: 0x006A42E0
void CCCreature::UpdateModelOnScreen()
{
    modelOnScreen = 0;
    Graphics::IBaseObject* model = (Graphics::IBaseObject*)CCObject::GetModelObject();
    if (model == 0)
    {
        return;
    }
    if ((model->GetFlags() & 0x20) == 0)
    {
        CAppearance* app = appearance;
        if (app == 0 || app->appearanceType != 0xe)
        {
            int handle = selectionVfxHandle;
            if (handle == -1)
            {
                return;
            }
            CCObject* obj = g_clientExoApp->GetObjectById(handle);
            if (obj == 0)
            {
                return;
            }
            Graphics::IBaseObject* m2 = (Graphics::IBaseObject*)obj->CCObject::GetModelObject();
            if (m2 == 0)
            {
                return;
            }
            if ((m2->GetFlags() & 0x20) == 0)
            {
                return;
            }
        }
    }
    modelOnScreen = 1;
}
