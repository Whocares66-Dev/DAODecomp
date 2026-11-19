namespace GraphicsStructures {

class PhysicsSpriteParticle {
public:
    int pad0[0x30 / 4];
};

template<class T>
class Array {
public:
    Array(unsigned int n);
    ~Array();
private:
    int pad0[3];
};

class ObjectNodeBase0 {
public:
    virtual ~ObjectNodeBase0() {}
    virtual void Notify0();
};

class IfaceAt4 {
public:
    virtual void Notify4();
};

class IfaceAt8 {
public:
    virtual void Notify8();
};

class IfaceAtC {
public:
    virtual void NotifyC();
};

class IfaceAt180 {
public:
    virtual void Notify180();
};

class ObjectNode : public ObjectNodeBase0, public IfaceAt4, public IfaceAt8, public IfaceAtC {
public:
    virtual ~ObjectNode();
    void ReleaseDrawBatch();
private:
    int pad0[(0x180 - 0x10) / 4];
};

class ObjectNodeEmitter : public ObjectNode, public IfaceAt180 {
public:
    ObjectNodeEmitter(void* owner, void* blueprint);
    virtual ~ObjectNodeEmitter();
};

class ObjectNodeEmitterSprite : public ObjectNodeEmitter {
public:
    ObjectNodeEmitterSprite(void* owner, void* blueprint);
    virtual ~ObjectNodeEmitterSprite();
private:
    int pad1[(0x500 - 0x184) / 4];
    Array<PhysicsSpriteParticle> particles;
    bool unk50C;
    int unk510;
};

}

// FUNCTION: 0x00552340
GraphicsStructures::ObjectNodeEmitterSprite::ObjectNodeEmitterSprite(void* owner, void* blueprint)
    : ObjectNodeEmitter(owner, blueprint), particles(0x100)
{
    unk50C = false;
    unk510 = 0;
}
