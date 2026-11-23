// The map header provides its own fixed-layout string and tree declarations.
#define std NamedWStringMapDetails
#include "NamedWStringMap.h"  // verified class header (tools/adopt.py)
#undef std
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
namespace std {
template<> vector<void*>::vector(size_type);
template<> void vector<void*>::_Tidy();
}

namespace Renderer {
class FrameBufferEffect {
public:
    FrameBufferEffect(const void* name);
    virtual ~FrameBufferEffect();
    virtual void Run();
    void UpdateDependencies(unsigned int flags);
    void DeleteResources();
private:
    unsigned char enabled;
    std::wstring name;
    std::vector<void*> stages;
    NamedWStringMap resources;
    std::vector<void*> dependents;
    std::vector<void*> requirements;
    unsigned int layer;
    int minLod;
    unsigned char availability;
};
}

// FUNCTION: 0x00461400
Renderer::FrameBufferEffect::FrameBufferEffect(const void* name)
    : enabled(0), stages(0), resources(0), dependents(0), requirements(0) {
    layer = 0;
    minLod = 0;
    availability = 0;
    ((ECBase::ECString*)&this->name)->Assign((const wchar_t*)name);
}
