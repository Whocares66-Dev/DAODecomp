// ObjectNode.h describes the emitter's storage, including the renderable
// interface at +0x180 as padding. Use its offsets for the polymorphic layout.
#define ObjectNodeEmitter ObjectNodeEmitterHeaderView
#include "GraphicsStructures/ObjectNode.h"
#undef ObjectNodeEmitter

namespace Graphics {
class IRenderableNode {
public:
    virtual int GetPrimitiveCount();
};
}
namespace GraphicsStructures {

class SpriteParticle;

template<class T>
class Array {
public:
    void SetSize(int n);
private:
    int pad[8];
};

class ObjectNodeEmitter : public ObjectNode, public Graphics::IRenderableNode {
public:
    virtual void* GetExportValue(int, unsigned char*);
    virtual void CollectResourceFootprint(void*);
    int pad184[(sizeof(((ObjectNodeEmitterHeaderView*)0)->pad180) - sizeof(Graphics::IRenderableNode)) / sizeof(int)];
    ObjectNodeEmitterBlueprint* emitterBlueprint;
};
class ObjectNodeEmitterSprite : public ObjectNodeEmitter {
public:
    ObjectNodeEmitterSprite(void* owner, void* blueprint);
    virtual ~ObjectNodeEmitterSprite();

private:
    int pad1[(0x500 - sizeof(ObjectNodeEmitter)) / 4];
};

extern unsigned int ParticleRandomSeedRibbon;

template<class T>
class ObjectNodeEmitterSpriteLinked : public ObjectNodeEmitterSprite {
public:
    ObjectNodeEmitterSpriteLinked(void* owner, void* blueprint);
    virtual ~ObjectNodeEmitterSpriteLinked();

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

template GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::SpriteParticle>::ObjectNodeEmitterSpriteLinked(void*, void*);
