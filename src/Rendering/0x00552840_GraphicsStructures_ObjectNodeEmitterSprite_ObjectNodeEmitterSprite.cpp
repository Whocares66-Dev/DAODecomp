namespace GraphicsStructures {

class SpriteParticle;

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

class ObjectNode : public ObjectNodeBase0, public IfaceAt4, public IfaceAt8, public IfaceAtC {
public:
    virtual ~ObjectNode();
    void ReleaseDrawBatch();
private:
    int pad0[(0x170) / 4];
};

class IfaceAt180 {
public:
    virtual void Notify180();
};

class ObjectNodeEmitter : public ObjectNode, public IfaceAt180 {
public:
    ObjectNodeEmitter(void* owner, void* blueprint);
    virtual ~ObjectNodeEmitter();
};

template<class T>
class Array {
public:
    Array(unsigned int n);
    ~Array();
private:
    int pad0[3];
};

class ObjectNodeEmitterSprite : public ObjectNodeEmitter {
public:
    ObjectNodeEmitterSprite(void* owner, void* blueprint);
    virtual ~ObjectNodeEmitterSprite();
    virtual void Notify180() {}
private:
    int pad1[(0x500 - 0x184) / 4];
    Array<SpriteParticle> particles;
    unsigned char unk50c;
    int unk510;
};

}

// FUNCTION: 0x00552840
GraphicsStructures::ObjectNodeEmitterSprite::ObjectNodeEmitterSprite(void* owner, void* blueprint)
    : ObjectNodeEmitter(owner, blueprint), particles(0x100)
{
    unk50c = 0;
    unk510 = 0;
}
