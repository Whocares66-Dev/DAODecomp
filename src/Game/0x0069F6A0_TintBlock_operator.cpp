#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"


namespace Math {

}

class TintBlock {
public:
    ECBase::ECString name;
    Math::VectorUA4f colours[10];
    void* operator=(const void* source);
};

// FUNCTION: 0x0069F6A0
void* TintBlock::operator=(const void* source)
{
    TintBlock* s = (TintBlock*)source;
    this->name = s->name;
    colours[0].Math::VectorUA4f::VectorUA4f(s->colours[0]);
    colours[1].Math::VectorUA4f::VectorUA4f(s->colours[1]);
    colours[2].Math::VectorUA4f::VectorUA4f(s->colours[2]);
    colours[3].Math::VectorUA4f::VectorUA4f(s->colours[3]);
    colours[4].Math::VectorUA4f::VectorUA4f(s->colours[4]);
    colours[5].Math::VectorUA4f::VectorUA4f(s->colours[5]);
    colours[6].Math::VectorUA4f::VectorUA4f(s->colours[6]);
    colours[7].Math::VectorUA4f::VectorUA4f(s->colours[7]);
    colours[8].Math::VectorUA4f::VectorUA4f(s->colours[8]);
    colours[9].Math::VectorUA4f::VectorUA4f(s->colours[9]);
    return this;
}
