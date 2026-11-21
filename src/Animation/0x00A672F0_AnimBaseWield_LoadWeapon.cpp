#include <windows.h>

namespace std {
class wstring {
public:
    wstring(const wchar_t* text);
    wstring(const char* text);
    ~wstring();
    int pad[7];
};

template<class T> class vector {
public:
    explicit vector(unsigned int n);
    ~vector();
    void resize(unsigned int n);
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    int proxy;
    T* first;
    T* last;
    T* end;
};
}

namespace Graphics {
class MaterialObjectInstance {
public:
    void SetTextureParameter(const void* name, const void* resourceName);
};
}

namespace Graphics { class IRenderableNode; }

namespace PtrVector_AtOrDefault {
extern Graphics::IRenderableNode* s_default;
}

namespace Graphics {
class IRenderableNode {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual Graphics::MaterialObjectInstance* GetMaterialInstance();
};

class IBaseObject {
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
    virtual void GetNodesOfKind(int flag, std::vector<IRenderableNode*>* list);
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
    virtual void SetTintColor(void*);
};
}

class AnimModelLods {
public:
    bool LoadModel(void* modelNames, void* name, int a, int b, int c, int d);
    char pad0[4];
    Graphics::IBaseObject* currentModel;
};

class AnimBase {
public:
    virtual ~AnimBase();
    void AddModelToScene(void* model);
    char pad0[0x230 - 4];
};

class AnimBaseWield : public AnimBase {
public:
    bool LoadWeapon(void* modelNames, unsigned char slot, int a, int b, int c);
    AnimModelLods* weaponLods[2];
    int weaponAttachIndex[2];
};

// FUNCTION: 0x00A672F0
bool AnimBaseWield::LoadWeapon(void* modelNames, unsigned char slot, int a, int b, int c)
{
    bool loaded;
    unsigned char idx = (unsigned char)(slot - 3);
    if (idx <= 1) {
        unsigned int i;
        {
            std::wstring tag(L"weapon");
            loaded = weaponLods[idx]->LoadModel(modelNames, &tag, a, b, c, 0);
        }
        weaponAttachIndex[idx] = -1;
        if (loaded) {
            AddModelToScene(weaponLods[idx]->currentModel);
            static std::vector<Graphics::IRenderableNode*> s_meshList(0);
            s_meshList.resize(0);
            AnimModelLods* lod = weaponLods[idx];
            Graphics::IBaseObject* weapon = lod->currentModel;
            weapon->GetNodesOfKind(1, &s_meshList);

            c = s_meshList.size();
            for (i = 0; (int)i < c; ++i) {
                Graphics::IRenderableNode** p;
                if (s_meshList.first != 0) {
                    if (i < s_meshList.size()) p = s_meshList.first + i;
                    else p = &PtrVector_AtOrDefault::s_default;
                } else p = &PtrVector_AtOrDefault::s_default;
                Graphics::IRenderableNode* obj = *p;
                Graphics::MaterialObjectInstance* mo = obj->GetMaterialInstance();
                if (mo != 0) {
                    std::wstring gore("Gore_Default");
                    std::wstring mml(L"mml_tGoreMap");
                    mo->SetTextureParameter(&mml, &gore);
                }
            }
            weaponLods[idx]->currentModel->SetTintColor((char*)this + 0x1c);
        }
    } else { loaded = false; }
    return loaded;
}

