#include <new>

namespace Math {
class VectorUA4f {
public:
    VectorUA4f(const void* src);
};
}

class VisualEffectParams {
public:
    char* pad0[3];
    Math::VectorUA4f* tint;
    void SetTint(void* rgba);
};

// FUNCTION: 0x007E9B50
void VisualEffectParams::SetTint(void* rgba)
{
    if (this->tint == 0) {
        this->tint = (Math::VectorUA4f*)operator new(0x10);
    }
    this->tint->Math::VectorUA4f::VectorUA4f(rgba);
}
