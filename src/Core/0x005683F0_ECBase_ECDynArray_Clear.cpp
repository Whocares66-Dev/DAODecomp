#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointer.h"
namespace GraphicsStructures { class ObjectBlueprint; }

typedef Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> BlueprintPointer;
// the vector's erase is out of line (0x0057A680)
template<> std::vector<BlueprintPointer>::iterator std::vector<BlueprintPointer>::erase(iterator first, iterator last);

// ECDynArray<SynchSafePointer<?>>::operator= 0x00568430 calls it; ObjectBlueprint::Instantiate 0x00568590 assigns the
// <ObjectBlueprint> array through that operator= (Assign 0x00568570)
// FUNCTION: 0x005683F0
template<> void ECBase::ECDynArray<BlueprintPointer>::Clear()
{
    this->erase(this->begin(), this->end());
}
