#include <new>
#include "Graphics/IMemoryFootprint.h" // verified class header (tools/adopt.py)

namespace Graphics
{
}

namespace Physics
{
class TiXmlNode : public Graphics::IMemoryFootprint
{
  public:
    TiXmlNode();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~TiXmlNode();
    TiXmlNode *ScalarDeletingDtor(unsigned flags);
};
} // namespace Physics

// FUNCTION: 0x004B6D70
Physics::TiXmlNode *Physics::TiXmlNode::ScalarDeletingDtor(unsigned flags)
{
    this->TiXmlNode::~TiXmlNode();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
