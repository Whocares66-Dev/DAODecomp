// Supply the literal constructor absent from the consolidated string declaration.
#define buffer buffer[8]; wstring(const wchar_t*); typedef wchar_t LiteralBufferExtent
#include "Graphics/MaterialObjectManager.h"  // verified class header (tools/adopt.py)
#undef buffer

// Keep the string temporary in word storage, as in the original declaration,
// so the header's character buffer does not introduce a /GS cookie.
struct MaterialSemanticName {
    unsigned storage[sizeof(std::wstring) / sizeof(unsigned)];
    __forceinline MaterialSemanticName(const wchar_t* text) {
        ((std::wstring*)storage)->std::wstring::wstring(text);
    }
    __forceinline ~MaterialSemanticName() {
        ((std::wstring*)storage)->std::wstring::~wstring();
    }
    __forceinline operator const std::wstring&() const {
        return *(const std::wstring*)storage;
    }
};

namespace Graphics {
class MaterialObjectInstance {
public:
    virtual void vf0(int flags);
    unsigned long long GetCategories();
};

class MaterialObjectRef {
public:
    void* FindSemantic(const std::wstring& name);
};

unsigned long long ParseMaterialCategory(const wchar_t* name);
unsigned long long ParseMaterialCategories(const wchar_t* name);

class IRenderableNode {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual MaterialObjectRef* GetMaterialInstance();
    char pad[0x24 - 0x4];
    unsigned int flags;
    void SyncUmbraProperties(unsigned int old);
};
}

namespace GraphicsStructures {
class ObjectNodeMesh {
public:
    char pad0[0x150];
    Graphics::MaterialObjectInstance* material150;
    void* owner154;
    char pad1[0x180 - 0x158];
    Graphics::IRenderableNode sub180;
    void CreateMaterialInstance(void* materialName);
};
}

// FUNCTION: 0x0055A050
void GraphicsStructures::ObjectNodeMesh::CreateMaterialInstance(void* materialName)
{
    Graphics::MaterialObjectManager* mgr = Graphics::MaterialObjectManager::Get();
    if (material150 != 0) {
        material150->vf0(1);
    }
    Graphics::MaterialObjectInstance* inst = static_cast<Graphics::MaterialObjectInstance*>(mgr->CreateInstance(materialName));
    material150 = inst;
    if (inst != 0) {
        static unsigned long long s_terrainCategory = Graphics::ParseMaterialCategory(L"terrain");
        static unsigned long long s_waterCategory = Graphics::ParseMaterialCategory(L"water");
        static unsigned long long s_vistaCategory = Graphics::ParseMaterialCategory(L"vista");
        static unsigned long long s_characterCategory = Graphics::ParseMaterialCategories(L"character");
        static unsigned long long s_propCategory = Graphics::ParseMaterialCategories(L"prop");

        if ((material150->GetCategories() & s_terrainCategory) != 0) {
            typedef void (__thiscall *SetFn)(void* self, int v);
            void* o = owner154;
            ((SetFn)(*(void***)((char*)o + 8))[0x9c / 4])((char*)o + 8, 0x400);
        }
        if ((material150->GetCategories() & s_waterCategory) != 0) {
            typedef void (__thiscall *SetFn)(void* self, int v);
            void* o = owner154;
            ((SetFn)(*(void***)((char*)o + 8))[0x9c / 4])((char*)o + 8, 0x40000);
        }
        if ((material150->GetCategories() & s_vistaCategory) != 0) {
            typedef void (__thiscall *SetFn)(void* self, int v);
            void* o = owner154;
            ((SetFn)(*(void***)((char*)o + 8))[0x9c / 4])((char*)o + 8, 0x800);
        }
        if ((material150->GetCategories() & s_characterCategory) != 0) {
            typedef void (__thiscall *SetFn)(void* self, int v);
            void* o = owner154;
            ((SetFn)(*(void***)((char*)o + 8))[0x9c / 4])((char*)o + 8, 0x100);
            Graphics::IRenderableNode* r = &sub180;
            unsigned int old = r->flags;
            r->flags = old | 0x4000;
            if ((old | 0x4000) != old) {
                r->SyncUmbraProperties(old);
            }
        }
        if ((material150->GetCategories() & s_propCategory) != 0) {
            typedef void (__thiscall *SetFn)(void* self, int v);
            void* o = owner154;
            ((SetFn)(*(void***)((char*)o + 8))[0x9c / 4])((char*)o + 8, 0x10000);
        }
        void* found;
        {
            MaterialSemanticName name(L"PSSM");
            found = sub180.GetMaterialInstance()->FindSemantic(name);
        }
        if (found != 0) {
            Graphics::IRenderableNode* r = &sub180;
            unsigned int old = r->flags;
            r->flags = old & 0xfffdffff;
            if ((old & 0xfffdffff) != old) {
                r->SyncUmbraProperties(old);
            }
        }
    }
}
