#include <Graphics/IMemoryFootprint.h>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace Graphics { class IResourceVisitable; }
#include <stdlib.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Multithreading { template<class T> struct SynchSafePointer { T* ptr; int unk4; }; }
namespace Math {  }
namespace ECBase { template<class T> struct ECDynArray { T* data; int size, capacity, unkC; }; }
namespace std { struct wstring { int pad[7]; }; }
namespace Graphics {
class Texture;
class MaterialParameterNames { public: static MaterialParameterNames* Get(); void* GetName(unsigned); };
class MaterialObjectInstance { public:
 void RemoveTextureParameter(void*); void SetTextureParameter(const void*,const void*);
 void RemoveVector4ArrayParameter(void*); void SetVector4ArrayParameter(void*,void*,bool);
 void RemoveVector4Parameter(void*); void SetParameter(void*,void*,int);
 void RemoveFloatParameter(void*); void SetFloatParameter(void*,float*,bool);
 void RemoveMatrixParameter(void*); void SetMatrixParameter(void*,const void*,bool);
};
}
namespace TexManager { class TextureManager { public: static TextureManager* Get(); const std::wstring& FindNameByTexture(const Multithreading::SynchSafePointer<Graphics::Texture>&); }; }
namespace std {
template<class T> struct less;
template<class T> class allocator;
template<class K, class V> struct pair;
template<class K, class V, class Compare, class Allocator, bool Multi>
struct _Tmap_traits {
    typedef K key_type;
    typedef V mapped_type;
};

template<class Traits> class _Tree {
public:
    struct _Node {
        _Node* left;
        _Node* parent;
        _Node* right;
        typename Traits::key_type key;
        typename Traits::mapped_type second;
        unsigned char color,isNil;
    };
    class const_iterator {
    public:
        __forceinline const_iterator() : owner(0), ptr(0) {}
        __forceinline const_iterator(const _Tree* c, _Node* p) : owner(c), ptr(p) {}
        __declspec(noalias) void _Inc();
        __forceinline _Node* operator->() const {
            const _Tree* c = owner;
            _Node* p = ptr;
            if (!c) _invalid_parameter_noinfo();
            if (p == c->head) _invalid_parameter_noinfo();
            return p;
        }
        __forceinline bool operator==(const const_iterator& other) const {
            const _Tree* c = owner;
            _Node* end = other.ptr;
            if (!c || c != other.owner) _invalid_parameter_noinfo();
            return ptr == end;
        }
        const _Tree* owner;
        _Node* ptr;
    };
    __forceinline _Node*& _Lmost() const { return head->left; }
    __forceinline const_iterator begin() const { return const_iterator(this, _Lmost()); }
    __forceinline const_iterator end() const { return const_iterator(this, head); }
    int unk0;
    _Node* head;
    unsigned count;
};

template<class K, class V>
class map : public _Tree<_Tmap_traits<K, V, less<K>, allocator<pair<const K, V> >, false> > {};
}

namespace Core {
template<class K, class V> class Map {
public:
    struct Iterator {
        typename std::map<K, V>::const_iterator it;
        bool valid;
    };
    __forceinline void Begin(Iterator& i) const {
        if (entries.count == 0) {
            i.valid = false;
        } else {
            i.it = entries.begin();
            i.valid = true;
        }
    }
    __forceinline V& Value(const Iterator& i) {
        return i.valid ? i.it->second : defaultValue;
    }
    __forceinline void Next(Iterator& i) const {
        if (i.valid) {
            i.it._Inc();
            if (i.it == entries.end()) i.valid = false;
        }
    }
    __forceinline K const& Key(const Iterator& i) const {
        return i.valid ? i.it->key : defaultKey;
    }
    std::map<K, V> entries;
    K defaultKey;
    V defaultValue;
};
}


template<class Traits> void std::_Tree<Traits>::const_iterator::_Inc() {
 _Node* p=ptr;
 if(!owner) _invalid_parameter_noinfo();
 if(p->isNil) _invalid_parameter_noinfo();
 else if(!p->right->isNil) {p=p->right;while(!p->left->isNil) p=p->left;ptr=p;}
 else { _Node* parent;while(!(parent=p->parent)->isNil && p==parent->right) p=parent;ptr=parent; }
}
namespace Graphics {
class MaterialObject {
public:
    char pad0[0x78];
    Core::Map<unsigned, Multithreading::SynchSafePointer<Graphics::Texture>> textureDefaults;
    Core::Map<unsigned, ECBase::ECDynArray<Math::VectorUA4f>> vector4ArrayDefaults;
    Core::Map<unsigned, Math::VectorUA4f> vector4Defaults;
    Core::Map<unsigned, float> floatDefaults;
    char padE4[0x14];
    Core::Map<unsigned, void*> matrixDefaults;
};
}
namespace GraphicsStructures { namespace Morph {
class NodeInfo : public Graphics::IMemoryFootprint {
public:
    virtual ~NodeInfo();
    virtual void GetMemoryFootprint(int*, int*);
    float unk4, unk8, unkC;
    Graphics::IResourceVisitable* unk10;
    int unk14, unk18;
    bool unk1C;
    Graphics::MaterialObject* material;
    void ApplyMaterialParams(Graphics::MaterialObjectInstance*, bool);
};
// FUNCTION: 0x005696E0
void NodeInfo::ApplyMaterialParams(Graphics::MaterialObjectInstance* instance, bool remove)
{
    if (!material || !instance) return;
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    {
        Core::Map<unsigned, Multithreading::SynchSafePointer<Graphics::Texture>>& m = material->textureDefaults;
        Core::Map<unsigned, Multithreading::SynchSafePointer<Graphics::Texture>>::Iterator it;
        for (m.Begin(it); it.valid; m.Next(it)) {
            void* name = names->GetName(m.Key(it));
            if (!remove && m.Value(it).ptr)
                instance->SetTextureParameter(name, &TexManager::TextureManager::Get()->FindNameByTexture(m.Value(it)));
            else
                instance->RemoveTextureParameter(name);
        }
    }
    {
        Core::Map<unsigned, ECBase::ECDynArray<Math::VectorUA4f>>& m = material->vector4ArrayDefaults;
        Core::Map<unsigned, ECBase::ECDynArray<Math::VectorUA4f>>::Iterator it;
        for (m.Begin(it); it.valid; m.Next(it)) {
            void* name = names->GetName(m.Key(it));
            if (remove)
                instance->RemoveVector4ArrayParameter(name);
            else
                instance->SetVector4ArrayParameter(name, &m.Value(it), false);
        }
    }
    {
        Core::Map<unsigned, Math::VectorUA4f>& m = material->vector4Defaults;
        Core::Map<unsigned, Math::VectorUA4f>::Iterator it;
        for (m.Begin(it); it.valid; m.Next(it)) {
            void* name = names->GetName(m.Key(it));
            if (remove)
                instance->RemoveVector4Parameter(name);
            else
                instance->SetParameter(name, &m.Value(it), false);
        }
    }
    {
        Core::Map<unsigned, float>& m = material->floatDefaults;
        Core::Map<unsigned, float>::Iterator it;
        for (m.Begin(it); it.valid; m.Next(it)) {
            void* name = names->GetName(m.Key(it));
            if (remove)
                instance->RemoveFloatParameter(name);
            else
                instance->SetFloatParameter(name, &m.Value(it), false);
        }
    }
    {
        Core::Map<unsigned, void*>& m = material->matrixDefaults;
        Core::Map<unsigned, void*>::Iterator it;
        for (m.Begin(it); it.valid; m.Next(it)) {
            void* name = names->GetName(m.Key(it));
            if (remove)
                instance->RemoveMatrixParameter(name);
            else
                instance->SetMatrixParameter(name, m.Value(it), false);
        }
    }
}
} }

