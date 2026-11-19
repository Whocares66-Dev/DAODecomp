namespace ECMemory {
void operator_delete(void* p);
}

namespace Physics {
class MeshShapeData {
public:
    virtual ~MeshShapeData();
};

class ShapePrototype {
public:
    virtual ~ShapePrototype();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other);
    virtual void Clone();
    char pad0[0xe0 - 4];
};

class MeshShapePrototype : public ShapePrototype {
public:
    virtual ~MeshShapePrototype();
    virtual void GetMemoryFootprint(unsigned int* sizeOut, unsigned int* extraOut);
    virtual void Clone();
    int unkE0;
    int unkE4;
    int unkE8;
    int unkEC;
    int unkF0;
    int unkF4;
    int unkF8;
    MeshShapeData* unkFC;
    int unk100;
    float unk104;
    int unk108;
    unsigned char unk10C;
};
}

// FUNCTION: 0x0081B690
Physics::MeshShapePrototype::~MeshShapePrototype()
{
    ECMemory::operator_delete((void*)unkF4);
    void* q = (void*)unkF8;
    ECMemory::operator_delete(q);
    if (unkFC) {
        void** vt = *(void***)unkFC;
        ((void (__thiscall*)(void*, int))vt[0])(unkFC, 1);
    }
}
