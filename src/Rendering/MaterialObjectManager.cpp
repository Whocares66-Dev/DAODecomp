#include "Graphics/MaterialObjectManager.h"
#include "General/SafePointer.h"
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
#define Stub ResourceStub
#include "Resources.h"
#undef Stub
#undef std

inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}
typedef Graphics::MaterialObjectManager::Handle Handle;
typedef WStringMap<Handle> MaterialMap;
// the map's operations the exe calls out of line
template<> Handle& std::map<ECBase::ECString, Handle>::operator[](const ECBase::ECString& key);
extern int DAT_00c3092c;
extern int DAT_00AF046C;
class Resource;
class Stub { public: Stub* GetDword_0x0(); ECBase::ECString* GetAddress_0x1C(); void AssignWString_0x1C(const ECBase::ECString*); };

class XMLParserBase { public: virtual void dummy(); virtual void Parse(); };

namespace XMLParser2 {
XMLParserBase* CreateXMLParser(void*, unsigned);
void DestroyXMLParser(XMLParserBase*);
}

namespace D3DDriver {
class D3DGraphicsDriverManager { public: virtual ~D3DGraphicsDriverManager(); virtual void AcquireGraphicsDriver(); virtual void ReleaseDriver(); virtual bool Initialize(); virtual void Shutdown(); virtual void vf14(); virtual void DestroyDriver(); virtual void* GetCurrentDriver(); static D3DGraphicsDriverManager* Get(); };
}

namespace Graphics {
class MaterialObjectInstance {
public:
    int pad0[0x38];
    MaterialObjectInstance(Handle* p);
};
}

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
    MaterialMap::Iterator i;
    for (materials.Begin(i); i.valid; materials.Next(i)) {
        Handle& h = const_cast<Handle&>(materials.Value(i));
        if (h.target != 0) {
            h.Get()->Load();
        }
    }
}

// From src/Rendering/0x004F7020_Graphics_MaterialObjectManager_GetMemoryFootprint.cpp
// FUNCTION: 0x004F7020
void Graphics::MaterialObjectManager::GetMemoryFootprint(int* first, int* second)
{
    int tmp;
    *first = 0;
    *second = 0;
    *first += sizeof(*this);
    *first += DAT_00c3092c * 2;
    MaterialMap::Iterator i;
    for (materials.Begin(i); i.valid; materials.Next(i)) {
        const ECBase::ECString& key = i.valid ? i.it->first : materials.name;
        *first += key.length() * sizeof(wchar_t);
        Handle& h = const_cast<Handle&>(materials.Value(i));
        if (h.target != 0) {
            int objectBytes;
            h.Get()->GetMemoryFootprint(&objectBytes, &tmp);
            *first += objectBytes;
            *second += tmp;
        }
    }
}

// From src/Rendering/0x004F7230_Graphics_MaterialObjectManager_Find.cpp
// FUNCTION: 0x004F7230
Handle Graphics::MaterialObjectManager::Find(void* name)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    return materials.GetOrDefault(*(const ECBase::ECString*)name);
}

// From src/Rendering/0x004F72D0_Graphics_MaterialObjectManager_Load.cpp
// FUNCTION: 0x004F72D0
Handle Graphics::MaterialObjectManager::Load(const ECBase::ECString* name)
{
    ECBase::ECString a(*name);
    ECBase::ECString b(*name);
    if (a.size() > 3) {
        ECBase::ECString sub = a.CheckedSubstring(a.size() - 4, ~0u);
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
    ECBase::ECString name2(*name);
    Handle obj(0);
    if (res.resource) {
        XMLParserBase* parser = XMLParser2::CreateXMLParser(res.Data(), res.Size());
        MaterialObjectBuilderXML2* builder = new MaterialObjectBuilderXML2(
            (XmlSource*)parser, D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver());
        parser->Parse();
        // the exe assigns through the plain SafePointer::Assign (0x00458420)
        reinterpret_cast<General::SafePointer<MaterialObject>&>(obj) = builder->TakeMaterialObject();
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
    materials.map.clear();
}

// From src/Rendering/0x004F76B0_Graphics_MaterialObjectManager_MaterialObjectManager.cpp
// FUNCTION: 0x004F76B0
Graphics::MaterialObjectManager::MaterialObjectManager()
    : materials(Handle(0)), mutex(true, 0)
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
    const ECBase::ECString& name = *((Stub*)((Stub*)object)->GetDword_0x0())->GetAddress_0x1C();
    Handle& h = materials.map[name];
    h = *(const Handle*)object;
    materials.map[name].MakeWeak();
}

// From src/Rendering/0x004F78E0_Graphics_MaterialObjectManager_GetObject.cpp
// FUNCTION: 0x004F78E0
Handle Graphics::MaterialObjectManager::GetObject(void* name)
{
    Handle result = Find(name);
    if (result.target == 0) {
        result = Load((const ECBase::ECString*)name);
        if (result.target != 0) {
            Register(&result);
        }
        if (result.target == 0) {
            int* other = GetDefaultMaterialName();
            if (!((ECBase::ECString*)name)->EqualsNoCase((ECBase::ECString*)other)) {
                result = GetObject(other);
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
    Handle local = GetObject(name);
    if (local.target == 0) {
        return 0;
    }
    Graphics::MaterialObjectInstance* inst = new Graphics::MaterialObjectInstance(&local);
    return inst;
}
