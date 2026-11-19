namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

namespace Multithreading {
class SynchSafePointer {
public:
    void* target;
    int unk4;
    SynchSafePointer(void* object);
    ~SynchSafePointer();
};
}

namespace GraphicsStructures {
class ObjectNodeBlueprint {
public:
    char pad0[0x130 - 4];
    ObjectNodeBlueprint();
    virtual ~ObjectNodeBlueprint();
};

class ObjectNodeLightProbeBlueprint : public ObjectNodeBlueprint {
public:
    std::wstring envMapName;
    Multithreading::SynchSafePointer envMapHandle;
    int unk154[(0x160 - 0x154) / 4];
    ObjectNodeLightProbeBlueprint();
    virtual ~ObjectNodeLightProbeBlueprint();
    void ClearIrradiance();
};
}

// FUNCTION: 0x0055FE50
GraphicsStructures::ObjectNodeLightProbeBlueprint::ObjectNodeLightProbeBlueprint()
    : GraphicsStructures::ObjectNodeBlueprint(), envMapHandle(0)
{
    ClearIrradiance();
}
