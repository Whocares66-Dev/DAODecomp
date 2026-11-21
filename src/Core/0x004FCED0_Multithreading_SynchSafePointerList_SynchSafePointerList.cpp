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
class MaterialPixelShader;
}

// FUNCTION: 0x004FCED0
template <class T>
Multithreading::SynchSafePointerList<T>::SynchSafePointerList()
{
    this->strongCount = 0;
}

void Instantiate_0x004FCED0()
{
    Multithreading::SynchSafePointerList<Graphics::MaterialPixelShader> x;
}
