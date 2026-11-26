#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointerListBase.h" // verified class header (tools/adopt.py)
#include "Graphics/MaterialVertexShader.h"
#include "Multithreading/SynchSafePointerBodies.h"
#include "GraphicsStructures/Morph.h"
#include "Multithreading/SynchSafePointer.h"

// From src/Core/0x00458420_General_SafePointer_Assign.cpp
namespace General
{
class SafePointer
{
public:
    void* target;
    bool weak;
    SafePointer& Assign(void* object);
};
}

// FUNCTION: 0x00458420
General::SafePointer& General::SafePointer::Assign(void* object)
{
    if (target != object) {
        if (target != 0) {
            int* vbt = *(int**)((char*)target + 0x4);
            Multithreading::SynchSafePointerListBase* list
                = (Multithreading::SynchSafePointerListBase*)((char*)target + 0x4 + vbt[1]);
            list->Remove((unsigned int)this, weak);
        }
        target = object;
        weak = 0;
        if (object != 0) {
            int* vbt = *(int**)((char*)object + 0x4);
            Multithreading::SynchSafePointerListBase* list
                = (Multithreading::SynchSafePointerListBase*)((char*)object + 0x4 + vbt[1]);
            list->AddHolder(this, 0);
        }
    }
    return *this;
}

// From src/Core/0x004D7310_Multithreading_SynchSafePointer_Release.cpp
// SynchSafePointer<T>::Release for the targets whose vbptr is at +0x30 (one body for the family, folded by the
// linker); instantiated here on one of them, Graphics::MaterialVertexShader (vbtable 0x00AF40C8 at +0x30).

// FUNCTION: 0x004D7310 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::Release
template void Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::Release();

// From src/Core/0x004FA0E0_Multithreading_SynchSafePointer_MakeWeak.cpp
// SynchSafePointer<T>::MakeWeak for the targets whose vbptr is at +4 (one body for the family, folded by the linker);
// instantiated here on one of them, GraphicsStructures::Morph (vbtable 0x00AF9EF4 at +4).

// FUNCTION: 0x004FA0E0 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::MakeWeak
template void Multithreading::SynchSafePointer<GraphicsStructures::Morph>::MakeWeak();

// From src/Core/0x004FD430_Multithreading_SynchSafePointer_MakeWeak.cpp
// SynchSafePointer<T>::MakeWeak for the targets whose vbptr is at +0x30 (one body for the family, folded by the
// linker); instantiated here on one of them, Graphics::MaterialVertexShader (vbtable 0x00AF40C8 at +0x30).

// FUNCTION: 0x004FD430 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::MakeWeak
template void Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::MakeWeak();

// From src/Core/0x004FD450_Multithreading_SynchSafePointer_MakeStrong.cpp
// SynchSafePointer<T>::MakeStrong for the targets whose vbptr is at +0x30 (one body for the family, folded by the
// linker); instantiated here on one of them, Graphics::MaterialVertexShader (vbtable 0x00AF40C8 at +0x30).

// FUNCTION: 0x004FD450 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::MakeStrong
template void Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::MakeStrong();

// From src/Core/0x00534A70_Multithreading_SynchSafePointer_SynchSafePointer.cpp
// SynchSafePointer<T>::SynchSafePointer for the targets whose vbptr is at +4 (one body for the family, folded by the
// linker); instantiated here on one of them, GraphicsStructures::Morph (vbtable 0x00AF9EF4 at +4).

// FUNCTION: 0x00534A70 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::SynchSafePointer
template Multithreading::SynchSafePointer<GraphicsStructures::Morph>::SynchSafePointer(void*);

// From src/Core/0x00569130_Multithreading_SynchSafePointer_operator.cpp
namespace Multithreading
{
}

// FUNCTION: 0x00569130
bool Multithreading::SynchSafePointer<int>::operator==(const SynchSafePointer& other) const
{
    return target == other.target;
}

// From src/Core/0x00572810_Multithreading_SynchSafePointer_MakeStrong.cpp
// SynchSafePointer<T>::MakeStrong for the targets whose vbptr is at +4 (one body for the family, folded by the linker);
// instantiated here on one of them, GraphicsStructures::Morph (vbtable 0x00AF9EF4 at +4).

// FUNCTION: 0x00572810 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::MakeStrong
template void Multithreading::SynchSafePointer<GraphicsStructures::Morph>::MakeStrong();
