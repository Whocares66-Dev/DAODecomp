namespace GraphicsStructures {

class ObjectNodeEmitterSpriteLinked {
public:
    unsigned int GetParticleCount();
private:
    char pad0[0x520];
    unsigned int unk520;
    unsigned int unk524;
};

}

// FUNCTION: 0x00584760
unsigned int GraphicsStructures::ObjectNodeEmitterSpriteLinked::GetParticleCount()
{
    unsigned int a = unk524;
    unsigned int b = unk520;
    unsigned int r = 0;
    if (a > b) {
        r = a - b;
    }
    if (a < b) {
        r = a - b + 0x100;
    }
    return r;
}
