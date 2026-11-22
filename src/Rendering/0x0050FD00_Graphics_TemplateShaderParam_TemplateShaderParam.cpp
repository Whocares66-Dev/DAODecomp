#include "Math/Matrix4x4f.h"  // verified class header (tools/adopt.py)
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
namespace Math {

}

namespace Graphics {
template <class T>
class TemplateShaderParam : public IMemoryFootprint {
public:
    virtual ~TemplateShaderParam();
    virtual void GetMemoryFootprint(int*, int*);
};

template <class T>
TemplateShaderParam<T>::~TemplateShaderParam() {}
}

// FUNCTION: 0x0050FD00
Graphics::TemplateShaderParam<Math::Matrix4x4f>::~TemplateShaderParam() {}
