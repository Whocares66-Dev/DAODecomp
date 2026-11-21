extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Graphics {
class ISceneInstance {
public:
    void RemoveObject(void* param_1, bool flag);
};
}

namespace GraphicsStructures {
class ILight {
public:
    virtual void vf00();
    virtual void MarkPriority();
};
}

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* begin;
    T* end;
    static T s_default;
    __forceinline unsigned Size() const { return begin == 0 ? 0 : (unsigned)(end-begin); }
    __forceinline T& Checked(unsigned i) const { if (!(i < Size())) _invalid_parameter_noinfo(); return begin[i]; }
    __forceinline T* At(unsigned i) const { if (i < Size()) return &Checked(i); return &s_default; }
};
}

class CutscenePlayer {
public:
    char pad0[0x1C];
    Graphics::ISceneInstance* scene;
    char pad1[0x140 - 0x20];
    int blendtree[4];
};

class CClientExoApp;
extern CClientExoApp* g_clientExoApp;

namespace Graphics {
class IBaseObject {
public:
    virtual ~IBaseObject();
};

}
class AnimBase {
public:
    virtual ~AnimBase();
    virtual void vf04();
    virtual void RemoveFromScene();
};

class CCreature {
public:
    virtual ~CCreature();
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
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
};

struct LightList {
    int unk0;
    GraphicsStructures::ILight** begin;
    GraphicsStructures::ILight** end;
};

namespace EC {
namespace Cutscene {
class Actor {
public:
    void SetModel(Graphics::IBaseObject* model, bool borrowed);
    void* GetMappedCreature();
    void* GetModelComponents();
    void AddAnimationTree(void* animName);

    char pad0[0x150];
    CutscenePlayer* player;
    Graphics::IBaseObject* model;
    char pad1[0x1B9 - 0x158];
    bool modelNotOwned;
    char pad2[0x1C0 - 0x1BA];
    unsigned int mappedCreatureId;
    char pad3[0x1E0 - 0x1C4];
    AnimBase* assembledEntity;
};
}
}

// FUNCTION: 0x007DE970
void EC::Cutscene::Actor::SetModel(Graphics::IBaseObject* newModel, bool borrowed)
{
    if (model != 0 && !modelNotOwned) {
        Graphics::ISceneInstance* s = player->scene;
        if (s != 0) {
            s->RemoveObject(model, false);
        }
        if (model != 0) {
            delete model;
            model = 0;
        }
    }
    if (mappedCreatureId != 0xffffffff && !modelNotOwned && g_clientExoApp != 0) {
        CCreature* mc = (CCreature*)GetMappedCreature();
        if (mc != 0) {
            mc->vf108();
            delete mc;
        }
    }
    if (assembledEntity != 0 && !modelNotOwned) {
        assembledEntity->RemoveFromScene();
        if (assembledEntity != 0) {
            delete assembledEntity;
            assembledEntity = 0;
        }
    }
    model = newModel;
    modelNotOwned = borrowed;
    AddAnimationTree(&player->blendtree);
    std::vector<GraphicsStructures::ILight*>* lv = (std::vector<GraphicsStructures::ILight*>*)GetModelComponents();
    if (lv != 0) {
        unsigned i;
        unsigned count = lv->begin == 0 ? 0 : (unsigned)(lv->end-lv->begin);
        i = 0;
        if (i < count) do {
            (*lv->At(i))->MarkPriority();
            ++i;
        } while (i < count);
    }
}
