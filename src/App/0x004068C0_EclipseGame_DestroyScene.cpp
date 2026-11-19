// Candidate for 0x004068C0 EclipseGame::DestroyScene. Check: python tools/daocheck.py <this file>

namespace std {
template<class A, class B> struct pair {
    A first;
    B second;
    pair();
};
template<class T> class list {
public:
    int pad[4];
};
template<class K, class V> struct map {
    void* erase(void* outIterator, void* iterator);
};
}

class Stub {
public:
    void* ListFrontOrDefault(void* it);
};

namespace ECBase {
template<class T> class ECList {
public:
    void* GetNext_0xC(void* it);
};
}

template<class T> class ECStack {
public:
    T* Top(void* it);
};

class GraphicsDevice {
public:
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual void unkC();
    virtual bool unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20(int v);
    virtual void* unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38(void* scene);
};

extern GraphicsDevice* g_graphics;

class EclipseGame {
public:
    char pad0[0x3c];
    std::list<void*> scenes;          // +0x3c
    void DestroyScene(void* scene);
};

// FUNCTION: 0x004068C0
void EclipseGame::DestroyScene(void* scene)
{
    int outIt[3];
    bool bl = false;
    std::pair<int[2], bool> it;
    if (scene != 0) {
        void* front = ((Stub*)&scenes)->ListFrontOrDefault(&it);
        void* cur = *(void**)front;
        while (it.second) {
            if (cur == scene) {
                void* pv = g_graphics->unk24();
                if (pv == cur) {
                    bl = true;
                }
                ((std::map<int, void*>*)&scenes)->erase(&outIt[0], &it);
                if (bl) {
                    int* top = ((ECStack<int>*)&scenes)->Top(&it);
                    int v = *(volatile int*)top;
                    g_graphics->unk20(v);
                }
                break;
            }
            cur = *(void**)((ECBase::ECList<int>*)&scenes)->GetNext_0xC(&it);
        }
        g_graphics->unk38(scene);
    }
}
