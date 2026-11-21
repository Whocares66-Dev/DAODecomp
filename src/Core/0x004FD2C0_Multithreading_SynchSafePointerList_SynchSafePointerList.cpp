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
class MaterialVertexShader;
}

// FUNCTION: 0x004FD2C0
template <>
Multithreading::SynchSafePointerList<Graphics::MaterialVertexShader>::SynchSafePointerList()
{
    strongCount = 0;
}
