// Candidate for 0x00583D10 GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::ObjectNodeEmitterMesh.

namespace Renderer {
class SubmissionQueueProgram {
public:
    SubmissionQueueProgram();
    ~SubmissionQueueProgram();
private:
    char pad0[0x58];
};
}

namespace GraphicsStructures {
class ObjectNodeEmitter {
public:
    ObjectNodeEmitter(void* owner, void* blueprint);
    virtual ~ObjectNodeEmitter();
    virtual void Vf0();
};

class MeshParticle {
};

template<class T> class Array {
public:
    Array(unsigned int capacity);
    ~Array();
private:
    int pad0[3];
};

class __declspec(novtable) EmitterVf4 { public: virtual void Vf4(); };
class __declspec(novtable) EmitterVf8 { public: virtual void Vf8(); };
class __declspec(novtable) EmitterVfC { public: virtual void VfC(); char pad0[0x170]; };
class __declspec(novtable) EmitterVf180 { public: virtual void Vf180(); };

template<class T> class ObjectNodeEmitterMesh : public ObjectNodeEmitter, public EmitterVf4, public EmitterVf8, public EmitterVfC, public EmitterVf180 {
public:
    ObjectNodeEmitterMesh(void* owner, void* blueprint);
    void GetMemoryFootprint(unsigned int* a, unsigned int* b);
private:
    char pad0[0x500 - 0x184];
    Array<T> particles;
    Renderer::SubmissionQueueProgram queue;
    int unk564;
};
}

// FUNCTION: 0x00583D10
GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::ObjectNodeEmitterMesh(void* owner, void* blueprint)
    : ObjectNodeEmitter(owner, blueprint), particles(0x100), queue()
{
    unk564 = 0;
}
