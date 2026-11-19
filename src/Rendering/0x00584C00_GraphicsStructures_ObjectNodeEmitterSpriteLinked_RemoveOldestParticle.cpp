namespace GraphicsStructures {

class ObjectNodeEmitterSpriteLinked {
public:
    static unsigned int __stdcall NextRingIndex(unsigned int index);
    void RemoveOldestParticle(unsigned int index);
private:
    char pad0[0x520];
    unsigned int ringIndex;
};

}

// FUNCTION: 0x00584C00
void GraphicsStructures::ObjectNodeEmitterSpriteLinked::RemoveOldestParticle(unsigned int index)
{
    ringIndex = NextRingIndex(ringIndex);
}
