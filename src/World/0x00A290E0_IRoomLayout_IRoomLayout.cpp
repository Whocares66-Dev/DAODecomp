namespace std {
template<class T> class vector {
public:
    void* _Myfirst;
    void* _Mylast;
    void* _Myend;
    int _Mypad;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace GraphicsStructures {
class SpeedTreeForest {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void Release(int flags);
    void DeleteAllInstances();
};
}

class TreeInstanceArray {
public:
    int pad0[5];
    void Clear();
    ~TreeInstanceArray() { Clear(); }
};

namespace Math {
class CollisionObject {
public:
    virtual ~CollisionObject() {}
    int pad0[(0x140 - 4) / 4];
};
}

namespace Renderer {
class FrameBufferEffects {
public:
    ~FrameBufferEffects();
};
}

namespace ECMemory {
void operator_delete(void* p);
void FreeSubPool(unsigned int id);
}

class IRoomLayout {
public:
    virtual ~IRoomLayout();
    virtual void vf04();
    virtual void EnsureFrameBufferEffects();
    virtual void vf0C();
    virtual void* GetSceneObject(unsigned int index);
    virtual unsigned int GetSceneObjectCount();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    int pad0[(0xB0 - 4) / 4];
    std::vector<void*> visibilityList;   // +0xB0
    std::vector<void*> lightVisList;     // +0xC0
    std::vector<void*> connectivityList; // +0xD0
    int pad1[(0x104 - 0xE0) / 4];
    GraphicsStructures::SpeedTreeForest* forest104; // +0x104
    GraphicsStructures::SpeedTreeForest* forest108; // +0x108
    TreeInstanceArray treeInstances;                // +0x10C
    Math::CollisionObject bounds;                   // +0x120
    Renderer::FrameBufferEffects* frameBufferEffects; // +0x260
    int pad3[(0x298 - 0x264) / 4];
    unsigned int poolIds[4];                        // +0x298
    std::vector<void*> sceneObjects;                // +0x2A8
};

// FUNCTION: 0x00A290E0
IRoomLayout::~IRoomLayout()
{
    if (forest104 != 0) {
        forest104->DeleteAllInstances();
        if (forest104 != 0) {
            forest104->Release(1);
        }
        forest104 = 0;
    }
    if (forest108 != 0) {
        forest108->DeleteAllInstances();
        if (forest108 != 0) {
            forest108->Release(1);
        }
        forest108 = 0;
    }
    Renderer::FrameBufferEffects* fbe = frameBufferEffects;
    if (fbe != 0) {
        fbe->~FrameBufferEffects();
        ECMemory::operator_delete(fbe);
        frameBufferEffects = 0;
    }
    unsigned int* p = &poolIds[2];
    int i = 2;
    do {
        ECMemory::FreeSubPool(p[-2]);
        ECMemory::FreeSubPool(*p);
        ++p;
        i = i - 1;
    } while (i != 0);
}
