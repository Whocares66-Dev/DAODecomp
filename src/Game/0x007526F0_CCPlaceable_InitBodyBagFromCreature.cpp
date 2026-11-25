#include "AnimBase.h"
#include "CCArea.h"
#include "CCObject.h"
#include "CCPlaceable.h"
#include "CGameObject.h"
#include "SEffectsHolder.h"
#include <string>
// The orientation buffer: its char member gives the frame the original's /GS cookie.
__declspec(align(16)) struct Quat4 {
    union {
        float v[4];
        char raw[16];
    };
};
template<> std::basic_string<wchar_t>::basic_string();
template<> std::basic_string<wchar_t>::~basic_string();






// FUNCTION: 0x007526F0
void CCPlaceable::InitBodyBagFromCreature(void* creature)
{
    int body = isBodyBag;
    if (body != 0)
    {
        HandleEmptiedContainer();
        if (destroyRequested == 0)
        {
            std::wstring name;
            Quat4 q;
            GetBodyBagModelName(&name, creature);
            SetIsBodyBag(0);
            LoadModel(&name, 0);
            CCArea* area = ((CCObject*)creature)->GetArea();
            void* scene = area->scene;
            AddToScene(scene);
            GetAnimation()->SetOrientation(((CCObject*)creature)->GetAnimation()->GetOrientation(&q));
            CCArea* a = GetArea();
            if (a != 0)
            {
                q.v[0] = position.x;
                q.v[1] = position.y;
                q.v[2] = position.z;
                q.v[2] = a->GroundHeight(&q, 0, 0);
                ((CCObject*)this)->SetPosition((Math::Vector4f*)&q, false);
            }
        }
    }
}
