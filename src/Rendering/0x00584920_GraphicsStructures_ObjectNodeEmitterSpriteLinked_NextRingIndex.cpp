class ObjectNodeEmitterSpriteLinked {
public:
    static unsigned int __stdcall NextRingIndex(unsigned int index);
};

// FUNCTION: 0x00584920
unsigned int __stdcall ObjectNodeEmitterSpriteLinked::NextRingIndex(unsigned int index)
{
    return (index + 1) & 0xff;
}
