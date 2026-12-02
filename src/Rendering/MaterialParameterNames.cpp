#include "Graphics/MaterialParameterNames.h"
#include "Multithreading/ScopedLock.h"

typedef StringMap<unsigned int, ECBase::ECString>::Map ParameterIdHash;
typedef stdext::hash_map<unsigned int, ECBase::ECString> ParameterNameHash;

template <> ParameterIdHash::iterator ParameterIdHash::_Mybase::lower_bound(const ECBase::ECString &);
template <> unsigned int &ParameterIdHash::operator[](const ECBase::ECString &);
template <> ECBase::ECString &ParameterNameHash::operator[](const unsigned int &);

// This StringMap lookup returns the checked iterator and a separate found flag.
// Keep its body visible so VC8 can keep the iterator fields across validation
// calls.
template <>
StringMap<unsigned int, ECBase::ECString>::Cursor StringMap<unsigned int, ECBase::ECString>::FUN_004C5BF0(
    const ECBase::ECString &name)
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

// FUNCTION: 0x005067A0
unsigned int Graphics::MaterialParameterNames::FindId(void *name)
{
    Multithreading::ScopedLock lock(&s_mutex, false);
    lock.Lock(-1);
    Cursor result = FUN_004C5BF0(*static_cast<const ECBase::ECString *>(name));
    if (result.second)
        return result.first->second;
    return 0xffffffff;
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
unsigned int Graphics::MaterialParameterNames::GetOrAddId(const ECBase::ECString &name)
{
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

// Compatibility for callers that still pass the name as void*.
unsigned int Graphics::MaterialParameterNames::GetOrAddId(void *name)
{
    return GetOrAddId(*static_cast<const ECBase::ECString *>(name));
}

template <> ParameterNameHash::iterator ParameterNameHash::_Mybase::lower_bound(const unsigned int &);
// The 12-byte result holds a checked hash iterator and a separate validity flag.
// FUNCTION: 0x00506730
template <> IdMap<ECBase::ECString>::Cursor IdMap<ECBase::ECString>::Find(const unsigned int &id)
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

// FUNCTION: 0x00506870
void *Graphics::MaterialParameterNames::GetName(unsigned int id)
{
    Multithreading::ScopedLock lock(&s_mutex, false);
    lock.Lock(-1);
    IdMap<ECBase::ECString>::Cursor found = ids.Find(id);
    if (found.second)
        return &found.first->second;
    static ECBase::ECString s_emptyName;
    return &s_emptyName;
}

unsigned int Graphics::MaterialParameterNames::s_nextId;

Multithreading::Mutex Graphics::MaterialParameterNames::s_mutex(1, 0);
