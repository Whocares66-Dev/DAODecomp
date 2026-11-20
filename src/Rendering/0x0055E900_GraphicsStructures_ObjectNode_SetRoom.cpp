namespace Core {
class Vec {
public:
    void GetVectorRange(void* outBegin, void* outEnd);
};
}

namespace Graphics {
class IAnimatableNode {
public:
    virtual ~IAnimatableNode() {}
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void SetRoom(void* room);
};
}

namespace GraphicsStructures {
class ObjectNode : public Graphics::IAnimatableNode {
public:
    int pad0[(0x10 - 4) / 4];
    int children[4];
    int pad1[(0x168 - 0x20) / 4];
    int roomId;
    void SetRoom(void* room);
};
}

// FUNCTION: 0x0055E900
void GraphicsStructures::ObjectNode::SetRoom(void* room)
{
    int id = -1;
    if (room != 0) {
        id = *(int*)((char*)room + 0x14);
    }
    roomId = id;
    ObjectNode** begin;
    ObjectNode** end;
    ((Core::Vec*)children)->GetVectorRange(&begin, &end);
    ObjectNode** p = begin;
    ObjectNode** e = end;
    for (; p != e; ++p) {
        (*p)->SetRoom(room);
    }
}
