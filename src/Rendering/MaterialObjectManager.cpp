#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#define _Tree ECStdTree
#define _Tree_const_iterator ECStdTreeIterator
#define wstring ECWString
#include "ECBase/ECString.h"
#undef wstring
#undef _Tree
#undef _Tree_const_iterator
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "../../include/Graphics/MaterialObjectManager.h"
#undef _Tree
#undef _Tree_const_iterator
#define std BuilderStd
#define ECBase BuilderECBase
#define Stub BuilderStub
#define MaterialObject BuilderMaterialObject
#include "Graphics/MaterialObjectBuilderXML2.h"
#undef MaterialObject
#undef Stub
#undef ECBase
#undef std
#define std ResourceStd
#define ECBase ResourceECBase
#define Stub ResourceStub
#include "Resources.h"
#undef Stub
#undef ECBase
#undef std
#include "ResourceHandle.h"

void __cdecl _invalid_parameter_noinfo();
typedef std::_Tree<int, RefHandle> MaterialTree;
typedef std::_Tree<std::wstring, RefHandle> FootprintTree;
struct ReloadState : public std::_Tree_const_iterator<int> { bool flag; };
struct MaterialIterator { std::_Tree_const_iterator<std::wstring, RefHandle> it; bool flag; };
extern int DAT_00c3092c;
extern int DAT_00AF046C;
class Resource;
class Stub { public: Stub* GetDword_0x0(); ECBase::ECString* GetAddress_0x1C(); void AssignWString_0x1C(const std::wstring*); };

class XMLParserBase { public: virtual void dummy(); virtual void Parse(); };

namespace XMLParser2 {
XMLParserBase* CreateXMLParser(void*, unsigned);
}

namespace XMLParser2 {
void DestroyXMLParser(XMLParserBase*);
}

namespace D3DDriver {
class D3DGraphicsDriverManager { public: virtual ~D3DGraphicsDriverManager(); virtual void AcquireGraphicsDriver(); virtual void ReleaseDriver(); virtual bool Initialize(); virtual void Shutdown(); virtual void vf14(); virtual void DestroyDriver(); virtual void* GetCurrentDriver(); static D3DGraphicsDriverManager* Get(); };
}

namespace std {
template<class K, class V> struct map {
    void* operator[](void* key);
};
}

namespace Graphics {
class MaterialObjectInstance {
public:
    int pad0[0x38];
    MaterialObjectInstance(Multithreading::SynchSafePointer<int>* p);
};
}

void* __cdecl operator_new(unsigned int size);

// From src/Rendering/0x004F6F30_Graphics_MaterialObjectManager_GetDefaultMaterialName.cpp
// FUNCTION: 0x004F6F30
int* Graphics::MaterialObjectManager::GetDefaultMaterialName()
{
    static int s_defaultMaterialName;
    return &s_defaultMaterialName;
}

// From src/Rendering/0x004F6F60_Graphics_MaterialObjectManager_ReloadAll.cpp
// FUNCTION: 0x004F6F60
void Graphics::MaterialObjectManager::ReloadAll()
{
    MaterialTree* t = &this->IMemoryFootprint_data;
    ReloadState it;
    it._Mytree = 0;
    it._Ptr = 0;
    if (t->size != 0) {
        MaterialTree::Node* b = t->head->left;
        MaterialTree* m = &IMemoryFootprint_data;
        it._Mytree = m;
        it._Ptr = b;
        it.flag = true;
        for (;;) {
            RefHandle* p;
            _ReadWriteBarrier();
            if (it.flag) {
                if (m == 0) _invalid_parameter_noinfo();
                if (b == m->head) _invalid_parameter_noinfo();
                p = &b->value;
            } else {
                p = &this->unk2C;
            }
            if (p->target != 0) {
                p->Get()->Load();
            }
            if (!it.flag) break;
            it._Inc();
            m = it._Mytree;
            MaterialTree::Node* end = t->head;
            if (m == 0 || m != t) _invalid_parameter_noinfo();
            b = it._Ptr;
            if (b == end) break;
            if (!it.flag) break;
        }
    }
}

// From src/Rendering/0x004F7020_Graphics_MaterialObjectManager_GetMemoryFootprint.cpp
// FUNCTION: 0x004F7020
void Graphics::MaterialObjectManager::GetMemoryFootprint(int* first, int* second)
{
    MaterialObjectManager* self;
    int tmp;
    int* out = first;
    FootprintTree* tree;
    MaterialIterator iter;
    *out = 0;
    *second = 0;
    *out += sizeof(*this);
    *out += DAT_00c3092c * 2;
    FootprintTree* owner = (FootprintTree*)&IMemoryFootprint_data;
    self = this;
    iter.it.container = 0;
    iter.it.node = 0;
    if (owner->size != 0) {
        tree = owner;
        FootprintTree::Node* node = tree->head->left;
        bool cur = true;
        iter.it.container = owner;
        iter.it.node = node;
        iter.flag = cur;
        do {
            const std::wstring* key;
            if (cur) {
                if (!tree) _invalid_parameter_noinfo();
                if (node == tree->head) _invalid_parameter_noinfo();
                key = &node->key;
            } else key = (const std::wstring*)&self->unk10;
            *out += key->length * sizeof(wchar_t);
            const RefHandle* handle;
            if (cur) {
                if (!tree) _invalid_parameter_noinfo();
                if (node == tree->head) _invalid_parameter_noinfo();
                handle = &node->value;
            } else handle = &self->unk2C;
            if (handle->target) {
                Graphics::MaterialObject* d = handle->Get();
                int objectBytes;
                d->GetMemoryFootprint(&objectBytes, &tmp);
                *out += objectBytes;
                *second += tmp;
            }
            if (!cur) break;
            iter.it._Inc();
            std::_Tree_const_iterator<std::wstring, RefHandle> end = ((FootprintTree*)&self->IMemoryFootprint_data)->end();
            tree = static_cast<FootprintTree* volatile&>(iter.it.container);
            if (!tree || tree != end.container) _invalid_parameter_noinfo();
            node = iter.it.node;
            if (node == end.node) return;
        } while (cur = static_cast<volatile bool&>(iter.flag));
    }
}

// From src/Rendering/0x004F7230_Graphics_MaterialObjectManager_Find.cpp
// FUNCTION: 0x004F7230
Multithreading::SynchSafePointer<int> Graphics::MaterialObjectManager::Find(void* name)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    return Multithreading::SynchSafePointer<int>(((SafePointerNameMap*)&IMemoryFootprint_data)->FindOrDefault(name));
}

// From src/Rendering/0x004F72D0_Graphics_MaterialObjectManager_Load.cpp
// FUNCTION: 0x004F72D0
Multithreading::SynchSafePointer<int> __stdcall Graphics::MaterialObjectManager::Load(const std::wstring* name)
{
    std::wstring a(*name);
    std::wstring b(*name);
    if (a.size > 3) {
        std::wstring sub = a.substr(a.size - 4, ~0u);
        if (!((ECBase::ECString*)&sub)->EqualsNoCase(L".mao")) {
            a = a + L".mao";
            b = a;
        }
    } else {
        a = a + L".mao";
        b = a;
    }
    a = a + L".xml";
    Resources res = Resources::Find(&a, DAT_00AF046C);
    if (!res.resource) {
        a = b;
        res = Resources::Find(&a, DAT_00AF046C);
    }
    std::wstring name2(*name);
    Multithreading::SynchSafePointer<int> obj(0);
    if (res.resource) {
        XMLParserBase* parser = XMLParser2::CreateXMLParser(res.Data(), res.Size());
        MaterialObjectBuilderXML2* builder = new MaterialObjectBuilderXML2(
            (XmlSource*)parser, D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver());
        parser->Parse();
        obj.Assign(builder->TakeMaterialObject());
        delete builder;
        XMLParser2::DestroyXMLParser(parser);
    }
    if (!obj.target)
        return obj;
    if (*((Stub*)&obj)->GetDword_0x0()->GetAddress_0x1C() != (ECBase::ECString*)&name2)
        ((Stub*)&obj)->GetDword_0x0()->AssignWString_0x1C(&name2);
    return obj;
}

// From src/Rendering/0x004F7680_Graphics_MaterialObjectManager_Clear.cpp
// FUNCTION: 0x004F7680
void Graphics::MaterialObjectManager::Clear()
{
    std::_Tree<int, RefHandle>* t = &IMemoryFootprint_data;
    t->_Erase(t->head->parent);
    t->head->parent = t->head;
    t->size = 0;
    t->head->left = t->head;
    t->head->right = t->head;
}

// From src/Rendering/0x004F76B0_Graphics_MaterialObjectManager_MaterialObjectManager.cpp
// FUNCTION: 0x004F76B0
Graphics::MaterialObjectManager::MaterialObjectManager()
    : IMemoryFootprint_data(Multithreading::SynchSafePointer<int>(0)), mutex(true, 0)
{
}

// From src/Rendering/0x004F7730_Graphics_MaterialObjectManager_MaterialObjectManager.cpp
// FUNCTION: 0x004F7730
Graphics::MaterialObjectManager::~MaterialObjectManager()
{
}

// From src/Rendering/0x004F77C0_Graphics_MaterialObjectManager_Get.cpp
// FUNCTION: 0x004F77C0
Graphics::MaterialObjectManager* Graphics::MaterialObjectManager::Get()
{
    static Graphics::MaterialObjectManager s_instance;
    return &s_instance;
}

// From src/Rendering/0x004F7830_Graphics_MaterialObjectManager_Register.cpp
// FUNCTION: 0x004F7830
void Graphics::MaterialObjectManager::Register(void* object)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    void* name = ((Stub*)((Stub*)object)->GetDword_0x0())->GetAddress_0x1C();
    ResourceHandle* h = (ResourceHandle*)((std::map<int, RefHandle>*)&IMemoryFootprint_data)->operator[](name);
    h->operator=(*(const ResourceHandle*)object);
    void* p = ((std::map<int, RefHandle>*)&IMemoryFootprint_data)->operator[](name);
    ((Multithreading::SynchSafePointer<int>*)p)->MakeWeak();
}

// From src/Rendering/0x004F78E0_Graphics_MaterialObjectManager_GetObject.cpp
// FUNCTION: 0x004F78E0
Multithreading::SynchSafePointer<int> Graphics::MaterialObjectManager::GetObject(void* name)
{
    Multithreading::SynchSafePointer<int> result = Find(name);
    if (result.target == 0) {
        result.assign(Load(name));
        if (result.target != 0) {
            Register(&result);
        }
        if (result.target == 0) {
            int* other = GetDefaultMaterialName();
            if (!((ECBase::ECString*)name)->EqualsNoCase((ECBase::ECString*)other)) {
                result.assign(GetObject(other));
            }
            if (result.target == 0) {
                goto done;
            }
        }
    }
    result.CommitReference();
done:
    return result;
}

// From src/Rendering/0x004F79E0_Graphics_MaterialObjectManager_CreateInstance.cpp
// FUNCTION: 0x004F79E0
void* Graphics::MaterialObjectManager::CreateInstance(void* name)
{
    Multithreading::SynchSafePointer<int> local = GetObject(name);
    if (local.target == 0) {
        return 0;
    }
    Graphics::MaterialObjectInstance* inst = new Graphics::MaterialObjectInstance(&local);
    return inst;
}
