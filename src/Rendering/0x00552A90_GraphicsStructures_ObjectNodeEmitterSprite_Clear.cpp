namespace GraphicsStructures {

class SpriteParticle;
class Element80;

class SplatObjectVertexPool {
public:
    void ReleaseSlot(unsigned int id);
};

namespace ECBase {
template<class T>
class ECDynArray {
public:
    void* At(unsigned int i);
    int unk0;
    int count;
};
}

template<class T>
class Array {
public:
    void SetSize(unsigned int n);
    int unk0;
    int count;
};

class SplatBatch {
public:
    int pad0[2];
    SplatObjectVertexPool* pool;
    Array<Element80> slots;
};

class ObjectNodeEmitterSprite {
public:
    void Clear();
private:
    int pad0[(0x4d8) / 4];
    SplatBatch* batch;
    int pad1[(0x500 - 0x4dc) / 4];
    Array<SpriteParticle> particles;
};

}

// FUNCTION: 0x00552A90
void GraphicsStructures::ObjectNodeEmitterSprite::Clear()
{
    particles.SetSize(0);
    if (batch != 0) {
        unsigned int n = batch->slots.count;
        unsigned int i = 0;
        if (n > 0) {
            do {
                SplatBatch* b = batch;
                void* e = ((ECBase::ECDynArray<Element80>*)&b->slots)->At(i);
                b->pool->ReleaseSlot(*(unsigned int*)((char*)e + 0x40));
                i = i + 1;
            } while (i < n);
        }
        batch->slots.SetSize(0);
    }
}
