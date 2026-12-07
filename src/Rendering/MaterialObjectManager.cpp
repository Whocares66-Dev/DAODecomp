// The original translation unit of the object 0x004F6F30..0x004F7AA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Graphics/MaterialObjectManager.h"
#include "GraphicsStructures/Morph.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/MaterialObject.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObjectBuilderXML2.h"
#include "Resources.h"
#include "XMLParser2/IXMLParser.h"

typedef Graphics::MaterialObjectManager::Handle Handle;

typedef WStringMap<Handle> MaterialMap;

extern const unsigned int DAT_00AF046C;

class Resource;

namespace XMLParser2
{
IXMLParser *__cdecl CreateXMLParser(void *buffer, unsigned int length);

void __cdecl DestroyXMLParser(IXMLParser *parser);

} // namespace XMLParser2

// From
// src/Rendering/0x004F6F30_Graphics_MaterialObjectManager_GetDefaultMaterialName.cpp
// FUNCTION: 0x00ACF000 `dynamic initializer for 's_defaultMaterialName''
// FUNCTION: 0x00AD59B0 `dynamic atexit destructor for 's_defaultMaterialName''
static ECBase::ECString s_defaultMaterialName(L"Default_Miss01.mao");

// FUNCTION: 0x004F6F30
ECBase::ECString *Graphics::MaterialObjectManager::GetDefaultMaterialName()
{
    return &s_defaultMaterialName;
}

// From src/Rendering/0x004F6F60_Graphics_MaterialObjectManager_ReloadAll.cpp
// FUNCTION: 0x004F6F60
void Graphics::MaterialObjectManager::ReloadAll()
{
    MaterialMap::Iterator i;
    for (materials.Begin(i); i.valid; materials.Next(i))
    {
        Handle &h = const_cast<Handle &>(materials.Value(i));
        if (h.target != 0)
        {
            h.Get()->Load();
        }
    }
}

// From
// src/Rendering/0x004F7020_Graphics_MaterialObjectManager_GetMemoryFootprint.cpp
// FUNCTION: 0x004F7020
void Graphics::MaterialObjectManager::GetMemoryFootprint(int *first, int *second)
{
    int tmp;
    *first = 0;
    *second = 0;
    *first += sizeof(*this);
    *first += s_defaultMaterialName.length() * sizeof(wchar_t);
    MaterialMap::Iterator i;
    for (materials.Begin(i); i.valid; materials.Next(i))
    {
        const ECBase::ECString &key = i.valid ? i.it->first : materials.name;
        *first += key.length() * sizeof(wchar_t);
        Handle &h = const_cast<Handle &>(materials.Value(i));
        if (h.target != 0)
        {
            int objectBytes;
            h.Get()->GetMemoryFootprint(&objectBytes, &tmp);
            *first += objectBytes;
            *second += tmp;
        }
    }
}

// FUNCTION: 0x004F7140 WStringMap<Multithreading::SynchSafePointer<Graphics::MaterialObject> >::GetOrDefault

// FUNCTION: 0x004F71A0 Multithreading::SynchSafePointer<GraphicsStructures::Morph>::CopyFrom
template <>
void Multithreading::SynchSafePointer<GraphicsStructures::Morph>::CopyFrom(
    const Multithreading::SynchSafePointer<GraphicsStructures::Morph> &other)
{
    if (this != &other)
    {
        target = other.target;
        weak = other.weak;
        if (target != 0)
        {
            static_cast<const GraphicsStructures::Morph *>(target)->AddHolder(this, weak);
        }
    }
}

// From src/Rendering/0x004F7230_Graphics_MaterialObjectManager_Find.cpp
// FUNCTION: 0x004F7230
Handle Graphics::MaterialObjectManager::Find(const ECBase::ECString *name)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    return materials.GetOrDefault(*name);
}

// From src/Rendering/0x004F72D0_Graphics_MaterialObjectManager_Load.cpp
// FUNCTION: 0x004F72D0
Handle Graphics::MaterialObjectManager::Load(const ECBase::ECString *name)
{
    ECBase::ECString a(*name);
    ECBase::ECString b(*name);
    if (a.size() > 3)
    {
        ECBase::ECString sub = a.CheckedSubstring(a.size() - 4, ~0u);
        if (!((ECBase::ECString *)&sub)->EqualsNoCase(L".mao"))
        {
            a = a + L".mao";
            b = a;
        }
    }
    else
    {
        a = a + L".mao";
        b = a;
    }
    a = a + L".xml";
    Resources res = Resources::Find(a, DAT_00AF046C);
    if (!res.resource)
    {
        a = b;
        res = Resources::Find(a, DAT_00AF046C);
    }
    ECBase::ECString name2(*name);
    Handle obj(0);
    if (res.resource)
    {
        XMLParser2::IXMLParser *parser = XMLParser2::CreateXMLParser(res.Data(), res.Size());
        MaterialObjectBuilderXML2 *builder =
            new MaterialObjectBuilderXML2(parser, D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver());
        parser->Parse();
        // SynchSafePointer<?>::operator=(T*) 0x00458420 (the +4 family)
        obj = (MaterialObject *)builder->TakeMaterialObject();
        delete builder;
        XMLParser2::DestroyXMLParser(parser);
    }
    if (!obj.target)
        return obj;
    if (*(ECBase::ECString *)&obj.Get()->GetName() != (ECBase::ECString *)&name2)
        obj.Get()->SetName(name2);
    return obj;
}

// From src/Rendering/0x004F7680_Graphics_MaterialObjectManager_Clear.cpp
// FUNCTION: 0x004F7680
void Graphics::MaterialObjectManager::Clear()
{
    materials.map.clear();
}

// From
// src/Rendering/0x004F76B0_Graphics_MaterialObjectManager_MaterialObjectManager.cpp
// FUNCTION: 0x004F76B0
Graphics::MaterialObjectManager::MaterialObjectManager() : materials(Handle(0)), mutex(true, 0)
{
}

// From
// src/Rendering/0x004F7730_Graphics_MaterialObjectManager_MaterialObjectManager.cpp
// FUNCTION: 0x004F7730
Graphics::MaterialObjectManager::~MaterialObjectManager()
{
}

// From src/Rendering/0x004F77C0_Graphics_MaterialObjectManager_Get.cpp
// FUNCTION: 0x004F77C0
Graphics::MaterialObjectManager *Graphics::MaterialObjectManager::Get()
{
    static Graphics::MaterialObjectManager s_instance;
    return &s_instance;
}

// From src/Rendering/0x004F7830_Graphics_MaterialObjectManager_Register.cpp
// FUNCTION: 0x004F7830
void Graphics::MaterialObjectManager::Register(void *object)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    const ECBase::ECString &name = ((Handle *)object)->Get()->GetName();
    Handle &h = materials.map[name];
    h = *(const Handle *)object;
    materials.map[name].MakeWeak();
}

// From src/Rendering/0x004F78E0_Graphics_MaterialObjectManager_GetObject.cpp
// FUNCTION: 0x004F78E0
Handle Graphics::MaterialObjectManager::GetObject(const ECBase::ECString *name)
{
    Handle result = Find(name);
    if (result.target == 0)
    {
        result = Load(name);
        if (result.target != 0)
        {
            Register(&result);
        }
        if (result.target == 0)
        {
            ECBase::ECString *other = GetDefaultMaterialName();
            if (!const_cast<ECBase::ECString *>(name)->EqualsNoCase(*other))
            {
                result = GetObject(other);
            }
            if (result.target == 0)
            {
                goto done;
            }
        }
    }
    result.MakeStrong();
done:
    return result;
}

// From
// src/Rendering/0x004F79E0_Graphics_MaterialObjectManager_CreateInstance.cpp
// FUNCTION: 0x004F79E0
Graphics::MaterialObjectInstance *Graphics::MaterialObjectManager::CreateInstance(const ECBase::ECString *name)
{
    Handle local = GetObject(name);
    if (local.target == 0)
    {
        return 0;
    }
    Graphics::MaterialObjectInstance *inst = new Graphics::MaterialObjectInstance(&local);
    return inst;
}
