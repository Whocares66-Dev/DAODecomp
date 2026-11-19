namespace std {
class wstring {
public:
    int pad[7];
    ~wstring();
};
}

namespace Multithreading {
class SynchSafePointer {
public:
    void* target;
    int unk4;
    void Release();
};
}

namespace GraphicsStructures {
class ResourceHandle : public Multithreading::SynchSafePointer {
public:
    ~ResourceHandle() { Release(); }
};

class ObjectNodeBlueprint {
public:
    virtual ~ObjectNodeBlueprint();
    int pad[(0x130 - 4) / 4];
};

class ObjectNodeLightProbeBlueprint : public ObjectNodeBlueprint {
public:
    std::wstring envMapName;
    ResourceHandle envMapHandle;
    virtual ~ObjectNodeLightProbeBlueprint();
};
}

// FUNCTION: 0x0055FA10
GraphicsStructures::ObjectNodeLightProbeBlueprint::~ObjectNodeLightProbeBlueprint()
{
}
