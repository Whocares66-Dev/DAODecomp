// The original translation unit of the object 0x00506730..0x00506E30, functions in exe order (tools/tu_restore.py).
// tu_map starts it at 0x005067A0: 0x00506730 (ECHashMap<unsigned int, ECString>::FindCursor) is its first COMDAT;
// GetName 0x00506870 only matches with that body in the same unit (moving it to MaterialPass.cpp loses GetName).

#include "PCH/GraphicsPCH.h"
#include "Graphics/MaterialParameterNames.h"
#include "Multithreading/ScopedLock.h"
#include "ECBase/ECHashMap.h"

typedef ECBase::ECHashMap<ECBase::ECString, unsigned int>::Base ParameterIdHash;
typedef ECBase::ECHashMap<unsigned int, ECBase::ECString>::Base ParameterNameHash;

// The 12-byte result holds a checked hash iterator and a separate validity flag.
// FUNCTION: 0x00506730
template <>
ECBase::ECHashMap<unsigned int, ECBase::ECString>::Cursor ECBase::ECHashMap<unsigned int, ECBase::ECString>::FindCursor(
    const unsigned int &id)
{
    Cursor result;
    ParameterNameHash::iterator entry;
    entry = find(id);
    if (entry != end())
    {
        result.second = true;
        result.first = entry;
    }
    return result;
}

// This lookup returns the checked iterator and a separate found flag.
// Keep its body visible so VC8 can keep the iterator fields across validation
// calls.
template <>
inline __declspec(noinline) ECBase::ECHashMap<ECBase::ECString, unsigned int>::Cursor ECBase::ECHashMap<
    ECBase::ECString, unsigned int>::FindCursor(const ECBase::ECString &name)
{
    Cursor result;
    ParameterIdHash::iterator entry;
    entry = find(name);
    if (entry != end())
    {
        result.second = true;
        result.first = entry;
    }
    return result;
}

// FUNCTION: 0x005067A0
unsigned int Graphics::MaterialParameterNames::FindId(const ECBase::ECString *name)
{
    Multithreading::ScopedLock lock(&s_mutex, false);
    lock.Lock(-1);
    Cursor result = FindCursor(*name);
    if (result.second)
        return result.first->second;
    return 0xffffffff;
}

// FUNCTION: 0x00506870
ECBase::ECString *Graphics::MaterialParameterNames::GetName(unsigned int id)
{
    Multithreading::ScopedLock lock(&s_mutex, false);
    lock.Lock(-1);
    ECBase::ECHashMap<unsigned int, ECBase::ECString>::Cursor found = ids.FindCursor(id);
    if (found.second)
        return &found.first->second;
    static ECBase::ECString s_emptyName;
    return &s_emptyName;
}

// FUNCTION: 0x00506A00
Graphics::MaterialParameterNames::~MaterialParameterNames()
{
}

// FUNCTION: 0x00506BD0 ECBase::ECHashMap<unsigned int, ECBase::ECString>::ECHashMap
template <>
ECBase::ECHashMap<unsigned int, ECBase::ECString>::ECHashMap(ECBase::ECString value)
    : Base(Base::key_compare(), Base::allocator_type()), defaultKey(), defaultValue(value)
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
unsigned int Graphics::MaterialParameterNames::GetOrAddId(const ECBase::ECString *namePtr)
{
    const ECBase::ECString &name = *namePtr;
    Multithreading::ScopedLock lock(&s_mutex, false);
    lock.Lock(-1);
    if (HasKey(name))
        return (*this)[name];

    unsigned int &slot = (*this)[name];
    slot = s_nextId;
    ids[s_nextId] = name;
    unsigned int result = s_nextId++;
    return result;
}

unsigned int Graphics::MaterialParameterNames::s_nextId;

Multithreading::Mutex Graphics::MaterialParameterNames::s_mutex(1, 0);
