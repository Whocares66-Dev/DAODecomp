#include <windows.h>

namespace Renderer {
class SubmissionQueueProgram {
public:
    ~SubmissionQueueProgram();
    int pad0[0x64 / 4];
};
}

namespace GraphicsStructures {
class MeshParticle {
};

template<class T> class Array {
public:
    ~Array();
    int pad0[3];
};

class IfaceA4 {
public:
    virtual void Slot0();
};

class IfaceA8 {
public:
    virtual void Slot0();
};

class IfaceAC {
public:
    virtual void Slot0();
};

class IfaceA0 {
public:
    virtual ~IfaceA0() {}
};

class ObjectNodeEmitter : public IfaceA0, public IfaceA4, public IfaceA8, public IfaceAC {
public:
    virtual ~ObjectNodeEmitter();
private:
    int pad0[(0x180 - 0x10) / 4];
};

class IfaceB180 {
public:
    virtual void Slot0();
};

template<class T> class ObjectNodeEmitterMesh : public ObjectNodeEmitter, public IfaceB180 {
public:
    virtual ~ObjectNodeEmitterMesh();
private:
    int pad1[(0x500 - 0x184) / 4];
    Array<T> arr;
    Renderer::SubmissionQueueProgram sqp;
};
}

// FUNCTION: 0x00583340
GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::~ObjectNodeEmitterMesh()
{
}
