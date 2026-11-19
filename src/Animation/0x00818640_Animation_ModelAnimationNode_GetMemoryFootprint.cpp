#include <string.h>
namespace Animation {
class ModelAnimationNode {
public:
    void GetMemoryFootprint(unsigned int* bytes, unsigned int* other);
private:
    int unk0;
    const wchar_t* name;
};
}

// FUNCTION: 0x00818640
void Animation::ModelAnimationNode::GetMemoryFootprint(unsigned int* bytes, unsigned int* other)
{
    *bytes = 0;
    *other = 0;
    *bytes = *bytes + 0x20;
    *bytes = *bytes + wcslen(name) * 2;
}
