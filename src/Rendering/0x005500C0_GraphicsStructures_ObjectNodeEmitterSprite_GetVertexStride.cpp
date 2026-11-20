namespace GraphicsStructures {
class SpriteParticle;

template<class T>
class ObjectNodeEmitterSprite {
public:
    int GetVertexStride();
    char pad0[0x510];
    int unk510;
};
}

// FUNCTION: 0x005500C0
int GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::GetVertexStride()
{
    int stride = 0;
    switch (unk510) {
    case 0:
        stride = 0x20;
        break;
    case 1:
        stride = 0x44;
        break;
    }
    return stride;
}
