#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointer.h"
namespace GraphicsStructures { class ObjectBlueprint; }

// ObjectBlueprint::Instantiate 0x00568590
// FUNCTION: 0x00568570
template<> ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> >&
ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> >::Assign(const ECDynArray& other)
{
    this->operator=(other);
    return *this;
}
