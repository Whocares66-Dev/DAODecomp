namespace GraphicsStructures {

class ParticleModel;

class ObjectNodeEmitterBlueprint {
public:
    int pad0[0x130 / 4];
    unsigned char flags130;
    int pad1[(0x2c0 - 0x134) / 4];
    ParticleModel* meshParticleModel;

    int GetNodeSize();
};

}

// FUNCTION: 0x0055FFE0
int GraphicsStructures::ObjectNodeEmitterBlueprint::GetNodeSize()
{
    if (!meshParticleModel) {
        unsigned int size;
        if (flags130 & 1) {
            if (flags130 & 32) size = 0xa60;
            else size = 0xa40;
        } else {
            if (flags130 & 32) size = 0xa60;
            else size = 0xa40;
        }
        return size / 2;
    }
    return (flags130 & 1) ? 0 : 0x570;
}
