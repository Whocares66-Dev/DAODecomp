// Candidate for 0x005B0CD0 GraphicsStructures::ObjectNodeWeapontrail::GetMemoryFootprint.

namespace GraphicsStructures {

class ObjectNode {
public:
    void GetMemoryFootprint(unsigned int* size, unsigned int* shared);
};

class IMemoryFootprint {
public:
    virtual void Slot0();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* shared);
};

class VisObj {
public:
    char pad0[4];
    IMemoryFootprint imf;
};

class ObjectNodeWeapontrail {
public:
    char pad0[0x160];
    VisObj* field16c;
    void GetMemoryFootprint(unsigned int* size, unsigned int* shared);
};

// FUNCTION: 0x005B0CD0
void ObjectNodeWeapontrail::GetMemoryFootprint(unsigned int* size, unsigned int* shared)
{
    unsigned int* s = size;
    unsigned int* h = shared;
    *s = 0;
    *h = 0;
    *s = *s + 0x1e0;
    unsigned int a, b;
    if (field16c != 0) {
        (*(VisObj* volatile*)&field16c)->imf.GetMemoryFootprint(&a, &b);
        *s = *s + a;
        *h = *h + b;
    }
    reinterpret_cast<ObjectNode*>(this)->GetMemoryFootprint(&a, &b);
    *s = *s + a;
    *h = *h + b;
}

}
