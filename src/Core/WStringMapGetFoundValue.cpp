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

template <class T> T &WStringMap<T>::GetFoundValue(const FindResult &result)
{
    return result.found ? result.it->second : defaultValue;
}

// FUNCTION: 0x005B78D0 WStringMap<ECBase::ECString>::GetFoundValue
template ECBase::ECString &WStringMap<ECBase::ECString>::GetFoundValue(const FindResult &result);

template EclipsePrivate::CategoryData *&WStringMap<EclipsePrivate::CategoryData *>::GetFoundValue(
    const FindResult &result);

template CategoryDuckingEvent *&WStringMap<CategoryDuckingEvent *>::GetFoundValue(const FindResult &result);

template AnimBase::TreeClipCache *&WStringMap<AnimBase::TreeClipCache *>::GetFoundValue(const FindResult &result);

template ECBase::ECDynArray<SoundEventInstance *>
    *&WStringMap<ECBase::ECDynArray<SoundEventInstance *> *>::GetFoundValue(const FindResult &result);
