#include "Multithreading/SynchSafePointerListBase.h"  // verified class header (tools/adopt.py)
namespace Multithreading {


template <class T>
class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    SynchSafePointerList();
    virtual ~SynchSafePointerList();
};
}

namespace GraphicsStructures {
class Morph;
}

// FUNCTION: 0x0056B110
template <>
Multithreading::SynchSafePointerList<GraphicsStructures::Morph>::SynchSafePointerList()
{
    strongCount = 0;
}
