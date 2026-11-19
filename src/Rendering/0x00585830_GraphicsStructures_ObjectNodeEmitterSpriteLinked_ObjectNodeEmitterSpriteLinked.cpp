namespace GraphicsStructures {

class PhysicsSpriteParticle;

template<class T>
class Array {
public:
    void SetSize(unsigned int n);
private:
    char pad0[0x20];
};

class BlueprintFlags {
public:
    char pad0[0x203];
    unsigned char unk203;
};

class Blueprint {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual BlueprintFlags* GetFlags();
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
    char pad0[0x170];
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
private:
    char pad1[0x500 - 0x184];
};

extern unsigned int ParticleRandomSeedRibbon;

template<class T>
class ObjectNodeEmitterSpriteLinked : public ObjectNodeEmitterSprite {
public:
    ObjectNodeEmitterSpriteLinked(void* a, void* b);
    virtual ~ObjectNodeEmitterSpriteLinked() { ObjectNode::ReleaseDrawBatch(); }
private:
    Array<T> particles;
    unsigned int unk520;
    unsigned int unk524;
    unsigned int unk528;
    float unk52C;
};

}

// FUNCTION: 0x00585830
template<class T>
GraphicsStructures::ObjectNodeEmitterSpriteLinked<T>::ObjectNodeEmitterSpriteLinked(void* a, void* b)
    : ObjectNodeEmitterSprite(a, b)
{
    unk52C = 0.0f;
    unk520 = 0;
    unk524 = 0;
    unk528 = 0xffffffff;
    GraphicsStructures::Blueprint* bp = (GraphicsStructures::Blueprint*)b;
    BlueprintFlags* t = bp->GetFlags();
    if (t != 0) {
        float v;
        if (t->unk203 != 0) {
            ParticleRandomSeedRibbon = ParticleRandomSeedRibbon * 0x343fd + 0x269ec3;
            v = (float)(int)((ParticleRandomSeedRibbon >> 0x10) & 0x7fff) * 3.0518509447574615e-05;
        } else {
            v = 0.0f;
        }
        unk52C = v;
    }
    particles.SetSize(0x101);
}

template class GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::PhysicsSpriteParticle>;
