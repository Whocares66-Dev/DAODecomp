#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECDynArrayOps.h"
#include "Graphics/Material.h"
#include "Graphics/MaterialState.h"
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/Morph.h"
#include "Multithreading/SynchSafePointer.h"

// These four share one executable body (0x0057AB20): an index check, then the element's erase.
// FUNCTION: 0x0057AB20
template <>
inline __declspec(noinline) void ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::Material> >::RemoveAt(
    unsigned int index)
{
    if (index < size())
    {
        erase(begin() + index, begin() + index + 1);
    }
}

extern __declspec(selectany) void (
    ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::Material> >::*const g_emit_MaterialPtr_RemoveAt)(
    unsigned int) = &ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::Material> >::RemoveAt;

template <>
inline __declspec(noinline) void ECBase::ECDynArray<
    Multithreading::SynchSafePointer<Graphics::MaterialState> >::RemoveAt(unsigned int index)
{
    if (index < size())
    {
        erase(begin() + index, begin() + index + 1);
    }
}

extern
    __declspec(selectany) void (ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialState> >::*const
                                    g_emit_MaterialStatePtr_RemoveAt)(unsigned int) =
        &ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialState> >::RemoveAt;

template void ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::Mesh> >::VectorEraseAt(
    unsigned int);

template void ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::Morph> >::VectorEraseAt(
    unsigned int);
