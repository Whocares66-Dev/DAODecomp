#pragma once
#include "Graphics/MaterialObjectInstance.h"

namespace Graphics {
template<class T>
class MaterialObjectInstance::IParameterValueProvider {
public:
    virtual ~IParameterValueProvider();
    virtual void* Get() = 0;
    virtual void Set(const T* value) = 0;
    // The executable has a third pure virtual method at vftable offset 0x0C.
    virtual void unk0C() = 0;
};
}
