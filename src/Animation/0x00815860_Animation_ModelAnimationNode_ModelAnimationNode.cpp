#include <string.h>
namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b) = 0;
};
}

namespace Animation {
class ModelAnimationNode : public Graphics::IMemoryFootprint {
public:
    ModelAnimationNode();
    virtual void GetMemoryFootprint(unsigned int* bytes, unsigned int* other);
private:
    int unk0;
    const wchar_t* name;
};
}

void Animation::ModelAnimationNode::GetMemoryFootprint(unsigned int* bytes, unsigned int* other)
{
    *bytes = 0;
    *other = 0;
    *bytes = *bytes + 0x20;
    *bytes = *bytes + wcslen(name) * 2;
}

// FUNCTION: 0x00815860
Animation::ModelAnimationNode::ModelAnimationNode() {
}
