// Candidate for 0x00551370 GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::~ObjectNodeEmitterSprite.

namespace GraphicsStructures {

class PhysicsSpriteParticle {
public:
    int pad0[0x30 / 4];
};

template<class T>
class Array {
public:
    ~Array();
private:
    int pad0[4];
};

class ObjectNode {
public:
    virtual ~ObjectNode();
    void ReleaseDrawBatch();
};

class ObjectNodeEmitter : public ObjectNode {
public:
    virtual ~ObjectNodeEmitter();
};

class IfaceA { public: virtual void Fa(); };
class IfaceB { public: virtual void Fb(); };
class IfaceC { public: virtual void Fc(); int pad0[0x170 / 4]; };
class IfaceD { public: virtual void Fd(); };

class ObjectNodeEmitterSprite : public ObjectNodeEmitter, public IfaceA, public IfaceB, public IfaceC, public IfaceD {
public:
    virtual ~ObjectNodeEmitterSprite();
private:
    int pad0[(0x500 - 0x184) / 4];
    Array<PhysicsSpriteParticle> particles;
};

}

// FUNCTION: 0x00551370
GraphicsStructures::ObjectNodeEmitterSprite::~ObjectNodeEmitterSprite()
{
    ReleaseDrawBatch();
}
