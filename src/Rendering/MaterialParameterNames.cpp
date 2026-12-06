// The original translation unit of the object 0x00506730..0x00506E40, functions in exe order (tools/tu_restore.py).
// tu_map starts it at 0x005067A0: 0x00506730 (IdMap::Find, hash_map<unsigned int, wstring>::find) is its first COMDAT;
// GetName 0x00506870 only matches with that body in the same unit (moving it to MaterialPass.cpp loses GetName).

#include "PCH/GraphicsPCH.h"
#include "Graphics/MaterialParameterNames.h"
#include "Graphics/MaterialTechnique.h"
#include "Multithreading/ScopedLock.h"
#include "IdMap.h"
#include "ECBase/ECHashMap.h"

typedef StringMap<unsigned int, ECBase::ECString>::Map ParameterIdHash;
typedef IdMap<ECBase::ECString, unsigned int>::Map ParameterNameHash;

template <> ParameterIdHash::iterator ParameterIdHash::_Mybase::lower_bound(const ECBase::ECString &);
template <> unsigned int &ParameterIdHash::operator[](const ECBase::ECString &);

// This StringMap lookup returns the checked iterator and a separate found flag.
// Keep its body visible so VC8 can keep the iterator fields across validation
// calls.
template <>
inline __declspec(noinline) StringMap<unsigned int, ECBase::ECString>::Cursor StringMap<
    unsigned int, ECBase::ECString>::Find(const ECBase::ECString &name)
{
    Cursor result;
    ParameterIdHash::iterator entry;
    entry = map.find(name);
    if (entry != map.end())
    {
        result.second = true;
        result.first = entry;
    }
    return result;
}

// The 12-byte result holds a checked hash iterator and a separate validity flag.
// FUNCTION: 0x00506730
template <>
IdMap<ECBase::ECString, unsigned int>::Cursor IdMap<ECBase::ECString, unsigned int>::Find(const unsigned int &id)
{
    Cursor result;
    ParameterNameHash::iterator entry;
    entry = map.find(id);
    if (entry != map.end())
    {
        result.second = true;
        result.first = entry;
    }
    return result;
}

// FUNCTION: 0x005067A0
unsigned int Graphics::MaterialParameterNames::FindId(void *name)
{
    Multithreading::ScopedLock lock(&s_mutex, false);
    lock.Lock(-1);
    Cursor result = Find(*static_cast<const ECBase::ECString *>(name));
    if (result.second)
        return result.first->second;
    return 0xffffffff;
}

// FUNCTION: 0x00506870
void *Graphics::MaterialParameterNames::GetName(unsigned int id)
{
    Multithreading::ScopedLock lock(&s_mutex, false);
    lock.Lock(-1);
    IdMap<ECBase::ECString, unsigned int>::Cursor found = ids.Find(id);
    if (found.second)
        return &found.first->second;
    static ECBase::ECString s_emptyName;
    return &s_emptyName;
}

// FUNCTION: 0x00506A00
Graphics::MaterialParameterNames::~MaterialParameterNames()
{
}

// FUNCTION: 0x00506C60
Graphics::MaterialParameterNames::MaterialParameterNames() : NameMap(0)
{
}

// FUNCTION: 0x00506CD0
Graphics::MaterialParameterNames *Graphics::MaterialParameterNames::Get()
{
    static MaterialParameterNames s_instance;
    return &s_instance;
}

// FUNCTION: 0x00506D40
unsigned int Graphics::MaterialParameterNames::GetOrAddId(void *namePtr)
{
    const ECBase::ECString &name = *static_cast<const ECBase::ECString *>(namePtr);
    Multithreading::ScopedLock lock(&s_mutex, false);
    lock.Lock(-1);
    if (HasKey(name))
        return map[name];

    unsigned int &slot = map[name];
    slot = s_nextId;
    ids.map[s_nextId] = name;
    unsigned int result = s_nextId++;
    return result;
}

unsigned int Graphics::MaterialParameterNames::s_nextId;

Multithreading::Mutex Graphics::MaterialParameterNames::s_mutex(1, 0);

// FUNCTION: 0x00506E30
bool Graphics::MaterialTechnique::IsValid()
{
    return isValid;
}

// folded in the exe with Stub::GetAddress_0x4 (0x006EF100)
std::wstring *Graphics::MaterialTechnique::GetName()
{
    return &name;
}

// FUNCTION: 0x00506BD0 IdMap<ECBase::ECString, unsigned int>::IdMap
template <> IdMap<ECBase::ECString, unsigned int>::IdMap(ECBase::ECString value) : unk28(0), defaultValue(value)
{
}

template <>
ECBase::ECHashMap<unsigned int, ECBase::ECString>::ECHashMap(ECBase::ECString value)
    : defaultKey(0), defaultValue(value)
{
}
