namespace GraphicsStructures {

class ObjectNodeEmitterSprite {
public:
    void GetMemoryFootprint(unsigned int* a, unsigned int* b);
};

class ObjectNodeEmitterSpriteLinked : public ObjectNodeEmitterSprite {
public:
    void GetMemoryFootprint(unsigned int* a, unsigned int* b);
};

}

// FUNCTION: 0x00584860
void GraphicsStructures::ObjectNodeEmitterSpriteLinked::GetMemoryFootprint(unsigned int* a, unsigned int* b)
{
    unsigned int* pb = b;
    unsigned int* pa = a;
    *pa = 0;
    *pb = 0;
    *pa = *pa + 0x530;
    ObjectNodeEmitterSprite::GetMemoryFootprint((unsigned int*)&a, (unsigned int*)&b);
    *pa = *pa + (unsigned int)a;
    *pb = *pb + (unsigned int)b;
}
