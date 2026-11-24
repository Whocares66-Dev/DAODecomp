#include "ECBase/ECDynArray.h"
namespace GraphicsStructures {
class ObjectNodeEmitter {
public:
    int pad0[0x4dc / 4];
    unsigned char unk4DC;
    __forceinline void MarkForClear() { unk4DC = 1; }
};
}

extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace GraphicsStructures {
class Object {
public:
    void ClearEmittersOnNextUpdate();
private:
    int pad0[0x98 / 4];
    ECBase::ECDynArray<ObjectNodeEmitter*> emitters;
};
}

// FUNCTION: 0x005482C0
void GraphicsStructures::Object::ClearEmittersOnNextUpdate()
{
    unsigned int count = emitters.size();
    unsigned int i = 0;
    if (i < count) {
        do {
            emitters[i]->MarkForClear();
            ++i;
        } while (i < count);
    }
}
