#include <new>
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)

namespace Graphics {

}

namespace Physics {
class C_VisualScene : public Graphics::IMemoryFootprint {
public:
    C_VisualScene();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~C_VisualScene();
    C_VisualScene* ScalarDeletingDtor(unsigned flags);
};
}

// FUNCTION: 0x008CFE90
Physics::C_VisualScene* Physics::C_VisualScene::ScalarDeletingDtor(unsigned flags)
{
    this->C_VisualScene::~C_VisualScene();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
