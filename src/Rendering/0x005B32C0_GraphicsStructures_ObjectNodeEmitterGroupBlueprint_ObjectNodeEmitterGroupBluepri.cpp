namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
}

namespace GraphicsStructures {
class ObjectNodeBlueprint {
public:
    ObjectNodeBlueprint();
    virtual ~ObjectNodeBlueprint();
    virtual void GetMemoryFootprint(int* size, int* extra);
    char pad0[0x130 - 4];
};

class ObjectNodeEmitterGroupBlueprint : public ObjectNodeBlueprint {
public:
    ObjectNodeEmitterGroupBlueprint();
    virtual ~ObjectNodeEmitterGroupBlueprint();
    virtual void GetMemoryFootprint(int* size, int* extra);
    std::wstring unk130;
};
}

// FUNCTION: 0x005B32C0
GraphicsStructures::ObjectNodeEmitterGroupBlueprint::~ObjectNodeEmitterGroupBlueprint()
{
}
