#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "GraphicsStructures/ModelExport.h"
#include "Multithreading/SynchSafePointer.h"

namespace GraphicsStructures
{
class ObjectBlueprint;

} // namespace GraphicsStructures

typedef Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> BlueprintPointer;

// The executable calls this VC8 vector member out of line.
template <> std::vector<BlueprintPointer>::iterator std::vector<BlueprintPointer>::erase(iterator first, iterator last);

// FUNCTION: 0x00567D10 ECBase::ECDynArray<GraphicsStructures::ModelExport >::ECDynArray
template ECBase::ECDynArray<GraphicsStructures::ModelExport>::ECDynArray(unsigned int);

// FUNCTION: 0x005683F0
template <> inline __declspec(noinline) void ECBase::ECDynArray<BlueprintPointer>::Clear()
{
    this->erase(this->begin(), this->end());
}

extern __declspec(selectany) void (ECBase::ECDynArray<BlueprintPointer>::*const g_emit_BlueprintPointer_Clear0)() =
    &ECBase::ECDynArray<BlueprintPointer>::Clear;

// FUNCTION: 0x00568430 std::vector<Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint>>::operator=
template std::vector<BlueprintPointer> &std::vector<BlueprintPointer>::operator=(const std::vector<BlueprintPointer> &);

// FUNCTION: 0x00568570 ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> >::Assign
template <>
inline __declspec(noinline) ECBase::ECDynArray<BlueprintPointer> &ECBase::ECDynArray<BlueprintPointer>::Assign(
    const ECDynArray &other)
{
    std::vector<BlueprintPointer>::operator=(other);
    return *this;
}

extern __declspec(selectany) ECBase::ECDynArray<BlueprintPointer> &(
    ECBase::ECDynArray<BlueprintPointer>::*const g_emit_BlueprintPointer_Assign)(
    const ECBase::ECDynArray<BlueprintPointer> &) = &ECBase::ECDynArray<BlueprintPointer>::Assign;
