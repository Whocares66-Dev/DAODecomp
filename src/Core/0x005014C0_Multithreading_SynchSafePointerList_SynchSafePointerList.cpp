#include "Multithreading/SynchSafePointerListBase.h"  // verified class header (tools/adopt.py)
namespace Multithreading {


template <class T>
class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    SynchSafePointerList();
    virtual ~SynchSafePointerList();
};
}

namespace Graphics {
class MaterialObject;
}

// FUNCTION: 0x005014C0
template <class T>
Multithreading::SynchSafePointerList<T>::SynchSafePointerList()
{
    strongCount = 0;
}

template Multithreading::SynchSafePointerList<Graphics::MaterialObject>::SynchSafePointerList();
