#include "CCObject.h"
#include "Math/Vector4f.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> T ECDynArray<T>::s_default;
}


// FUNCTION: 0x006969F0
void CCObject::MoveLinkedObjects()
{
    unsigned int i = 0;
    unsigned int* p;
    while (i < attachedIds.size()) {
        unsigned int id = attachedIds[i];
        CCObject* obj = (CCObject*)GetObjectById(id);
        if (obj != 0) {
            obj->SetPosition(&position, false);
        }
        ++i;
    }
}






