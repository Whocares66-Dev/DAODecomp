namespace GraphicsStructures {

class SpriteParticle;

template<class T>
class Array {
public:
    void SetSize(int n);
private:
    int pad[8];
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

class ObjectNodeEmitterSprite : public ObjectNodeEmitter {
public:
    ObjectNodeEmitterSprite(void* owner, void* blueprint);
    virtual ~ObjectNodeEmitterSprite();
    virtual void Notify180() {}
private:
    int pad1[(0x500 - 0x184) / 4];
};

extern unsigned int ParticleRandomSeedRibbon;

template<class T>
class ObjectNodeEmitterSpriteLinked : public ObjectNodeEmitterSprite {
public:
    ObjectNodeEmitterSpriteLinked(void* owner, void* blueprint);
    virtual ~ObjectNodeEmitterSpriteLinked();
    virtual void Notify180() {}
private:
    Array<SpriteParticle> particles;
    unsigned int unk520;
    unsigned int unk524;
    unsigned int unk528;
    float unk52c;
};

}

template<class T>
GraphicsStructures::ObjectNodeEmitterSpriteLinked<T>::~ObjectNodeEmitterSpriteLinked()
{
    ObjectNode::ReleaseDrawBatch();
}

// FUNCTION: 0x00586090
template<class T>
GraphicsStructures::ObjectNodeEmitterSpriteLinked<T>::ObjectNodeEmitterSpriteLinked(void* owner, void* blueprint)
    : ObjectNodeEmitterSprite(owner, blueprint)
{
    unk52c = 0.0f;
    unk520 = 0;
    unk524 = 0;
    unk528 = 0xffffffff;
    void* obj = ((void* (__thiscall*)(void*))(*(void***)blueprint)[32])(blueprint);
    if (obj != 0) {
        float f;
        if (((char*)obj)[0x203] != 0) {
            ParticleRandomSeedRibbon = ParticleRandomSeedRibbon * 0x343fd + 0x269ec3;
            int r = (int)((ParticleRandomSeedRibbon >> 0x10) & 0x7fff);
            f = (float)r * 3.0518509447574615e-05;
        } else {
            f = 0.0f;
        }
        unk52c = f;
    }
    particles.SetSize(0x101);
}

template class GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::SpriteParticle>;
