// The parts argument is a temporary empty array: its constructor 0x004FC640 returns `this` in eax, passed as
// Instantiate's last argument, and its storage is released through the out-of-line _Tidy 0x00516970.
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectBlueprint.h"

template<> __declspec(nothrow) void std::vector<Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> >::_Tidy();

// FUNCTION: 0x0054FE20
void* GraphicsStructures::Object::CreateCopy(void* arg)
{
    if (blueprint.target != 0) {
        Object* inst;
        {
            inst = blueprint.Get()->Instantiate(*(const ECBase::ECString*)arg, unk30, groupsMask, 0,
                ECBase::ECDynArray<Multithreading::SynchSafePointer<ObjectBlueprint> >(0));
        }
        if (inst != 0) {
            Graphics::IBaseObject* b = inst;
            b->SetMorph(&morphRef, 0);
            return b;
        }
    }
    return 0;
}
