#include <new>

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Physics {
class TiXmlNode : public Graphics::IMemoryFootprint {
public:
    TiXmlNode();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~TiXmlNode();
    TiXmlNode* ScalarDeletingDtor(unsigned flags);
};
}

// FUNCTION: 0x004B6D70
Physics::TiXmlNode* Physics::TiXmlNode::ScalarDeletingDtor(unsigned flags)
{
    this->TiXmlNode::~TiXmlNode();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
