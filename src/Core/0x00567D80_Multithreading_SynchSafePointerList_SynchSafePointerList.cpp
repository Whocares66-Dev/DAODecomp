#include "Multithreading/SynchSafePointerListBase.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures {
class ObjectBlueprint;
}

namespace Multithreading {


template <class T>
class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    SynchSafePointerList();
    virtual ~SynchSafePointerList();
};
}

// FUNCTION: 0x00567D80
template <class T>
Multithreading::SynchSafePointerList<T>::SynchSafePointerList()
{
    this->strongCount = 0;
}

template Multithreading::SynchSafePointerList<GraphicsStructures::ObjectBlueprint>::SynchSafePointerList();
