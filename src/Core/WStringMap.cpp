#include "PCH/CorePCH.h"
#include "WStringMap.h"
#include "AnimBase.h"
#include "ECBase/ECDynArray.h"

namespace EclipsePrivate
{
struct CategoryData;

} // namespace EclipsePrivate
struct CategoryDuckingEvent;

class SoundEventInstance;

typedef WStringMap<ECBase::ECString *> OwnedStringMap;

typedef OwnedStringMap::Map::_Mybase OwnedStringTree;

// The library's std::map<std::wstring,unsigned int>::insert:
// PlatformWin32::LoadCursorFile 0x00415740 adds a cursor.
// FUNCTION: 0x004601F0
template <> inline __declspec(noinline) bool WStringMap<void *>::Insert(const ECBase::ECString &key, void *const &value)
{
    return map.insert(Map::value_type(key, value)).second;
}

// The engine's generic pointer-valued string map (PlatformWin32's cursors,
// InputModes' pushed groups, the console's names, PhysicsScene,
// FrameBufferEffect, InputNameTable and Gff4::File all construct it here). From
// src/Rendering/0x004F6EB0_NamedWStringMap_NamedWStringMap.cpp
// FUNCTION: 0x004F6EB0
template <> inline __declspec(noinline) WStringMap<void *>::WStringMap(void *defaultValue)
{
    this->defaultValue = defaultValue;
}

void dao_emit_WStringMap_void_ptr(WStringMap<void *> *p, const ECBase::ECString &key, void *value)
{
    new (p) WStringMap<void *>(value);
    p->Insert(key, value);
}

template <> void OwnedStringMap::ClearAndDeleteValues();

template <class T> T &WStringMap<T>::GetFoundValue(const FindResult &result)
{
    return result.found ? result.it->second : defaultValue;
}

// FUNCTION: 0x005B78D0 WStringMap<ECBase::ECString>::GetFoundValue
template ECBase::ECString &WStringMap<ECBase::ECString>::GetFoundValue(const FindResult &result);

// FUNCTION: 0x005C3FC0
template <> void OwnedStringMap::ClearAndDeleteValues()
{
    for (Map::iterator it = map.begin(); it != map.end(); ++it)
    {
        delete it->second;
    }
    map.clear();
}

template EclipsePrivate::CategoryData *&WStringMap<EclipsePrivate::CategoryData *>::GetFoundValue(
    const FindResult &result);

template CategoryDuckingEvent *&WStringMap<CategoryDuckingEvent *>::GetFoundValue(const FindResult &result);

template AnimBase::TreeClipCache *&WStringMap<AnimBase::TreeClipCache *>::GetFoundValue(const FindResult &result);

template ECBase::ECDynArray<SoundEventInstance *>
    *&WStringMap<ECBase::ECDynArray<SoundEventInstance *> *>::GetFoundValue(const FindResult &result);
