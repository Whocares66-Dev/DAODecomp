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
};

class ObjectNodeEmitter : public ObjectNode {
public:
    virtual ~ObjectNodeEmitter();
private:
    int pad0[(0x180 - 0x10) / 4];
};

class IfaceAt180 {
public:
    virtual void Notify180();
};

template<class T>
class Array {
public:
    ~Array();
private:
    int unk0;
};

class ObjectNodeEmitterSprite : public ObjectNodeEmitter, public IfaceAt180 {
public:
    virtual ~ObjectNodeEmitterSprite();
private:
    int pad1[(0x500 - 0x184) / 4];
    Array<SpriteParticle> particles;
};

}

// FUNCTION: 0x00550780
GraphicsStructures::ObjectNodeEmitterSprite::~ObjectNodeEmitterSprite()
{
    ObjectNode::ReleaseDrawBatch();
}
