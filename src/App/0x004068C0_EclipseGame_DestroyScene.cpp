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
}

class Stub {
public:
    void* ListFrontOrDefault(void* it);
};

namespace ECBase {
template<class T> class ECList {
public:
    void* GetNext_0xC(void* it);
    void* erase(void* outIterator, void* iterator);
};
}

template<class T> class ECStack {
public:
    T* Top(void* it);
};

namespace Graphics { class ISceneInstance; }
namespace Eclipse {
class IGraphicsInternal {
public:
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual void unkC();
    virtual bool unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void SetCurrentScene(Graphics::ISceneInstance* scene);
    virtual Graphics::ISceneInstance* GetCurrentScene();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void DestroyScene(Graphics::ISceneInstance* scene);
};

}
extern Eclipse::IGraphicsInternal* g_graphics;

class EclipseGame {
public:
    char pad0[0x3c];
    std::list<void*> scenes;          // +0x3c
    void DestroyScene(Graphics::ISceneInstance* scene);
};

// FUNCTION: 0x004068C0
void EclipseGame::DestroyScene(Graphics::ISceneInstance* scene)
{
    int outIt[3];
    bool bl = false;
    std::pair<int[2], bool> it;
    if (scene != 0) {
        void* front = ((Stub*)&scenes)->ListFrontOrDefault(&it);
        Graphics::ISceneInstance* cur = *(Graphics::ISceneInstance**)front;
        while (it.second) {
            if (cur == scene) {
                Graphics::ISceneInstance* pv = g_graphics->GetCurrentScene();
                if (pv == cur) {
                    bl = true;
                }
                ((ECBase::ECList<void*>*)&scenes)->erase(&outIt[0], &it);
                if (bl) {
                    int* top = ((ECStack<int>*)&scenes)->Top(&it);
                    Graphics::ISceneInstance* v = *(Graphics::ISceneInstance* volatile*)top;
                    g_graphics->SetCurrentScene(v);
                }
                break;
            }
            cur = *(Graphics::ISceneInstance**)((ECBase::ECList<int>*)&scenes)->GetNext_0xC(&it);
        }
        g_graphics->DestroyScene(scene);
    }
}
