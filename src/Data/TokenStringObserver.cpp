#include "SmartData/TokenStringObserver.h"
#include "Messages/Observer.h"
#include "SmartData/NullAttribute.h"
#include "SmartData/TokenManager.h"
#include "SmartData/TokenStringReplacer.h"
#include "ECBase/ECDynArray.h"

extern unsigned char DAT_00bf9b51;

template <> void std::vector<void *>::push_back(void *const &);
// Removing a pointer element does not throw. VC8 keeps only the base's unwind
// state in the destructor.
template <> void __declspec(nothrow) ECBase::ECDynArray<void *>::RemoveValue(void *const &);

namespace std
{
template <> vector<SmartData::IAttribute *>::vector(unsigned);
}

namespace std
{
template <> void vector<SmartData::IAttribute *>::_Tidy() throw();
}

namespace std
{
template <> vector<SmartData::TokenPath>::vector(unsigned);
}

namespace std
{
template <> vector<SmartData::TokenPath>::~vector();
}

namespace ECBase
{
template <> ECDynArray<SmartData::TokenPath>::ECDynArray(unsigned int);
}

namespace ECBase
{
template <> ECDynArray<SmartData::TokenPath>::~ECDynArray();
}

namespace SmartData
{
__forceinline Messages::Observable *GetObservable(IAttribute *attribute)
{
    // The verified IAttribute header still declares slot 0x48 with a void return.
    typedef Messages::Observable *(__thiscall * Accessor)(IAttribute *);
    return (*reinterpret_cast<Accessor **>(attribute))[0x48 / sizeof(Accessor)](attribute);
}
} // namespace SmartData

static __forceinline void **GetObserverSlot(std::vector<void *> &observers, unsigned index)
{
    if (index < observers.size())
    {
        return &observers[index];
    }
    return 0;
}

// FUNCTION: 0x005C6430
void SmartData::TokenStringObserver::UpdateAll(float dt)
{
    if (s_updateEnabled)
    {
        for (unsigned index = 0; index < s_all.size(); ++index)
        {
            static_cast<TokenStringObserver *>(*GetObserverSlot(s_all, index))->Update(dt);
        }
    }
}

// FUNCTION: 0x005C7550
void SmartData::TokenStringObserver::OnNotify(void *attribute)
{
    dirty = true;
    if (singlePath && attribute != finalAttribute)
    {
        finalAttribute = 0;
        resolved = false;
        dirty = true;
    }
}

// FUNCTION: 0x005C7580
void SmartData::TokenStringObserver::OnNotifierDestroyed(void *attribute)
{
    StopObservingAll();
    resolved = false;
    dirty = true;
    DAT_00bf9b51 = 1;
}

// FUNCTION: 0x005C7660
SmartData::TokenStringObserver::~TokenStringObserver()
{
    void *observer = this;
    s_all.RemoveValue(observer);
    DAT_00bf9b51 = 1;
}

// FUNCTION: 0x005C7A20
SmartData::TokenStringObserver::TokenStringObserver(void *path, float delayTime)
    : Messages::Observer(), text(*static_cast<const ECBase::ECString *>(path))
{
    delay = delayTime;
    elapsed = 0.0f;
    resolved = false;
    dirty = false;
    finalAttribute = 0;
    unk38 = -1;
    singlePath = true;
    path = this;
    s_all.push_back(path);
    DAT_00bf9b51 = 1;
}

// FUNCTION: 0x005C7AC0
void SmartData::TokenStringObserver::Resolve(Messages::Observable *skipOwner)
{
    if (s_updateEnabled)
    {
        StopObservingAll();
        ECBase::ECDynArray<IAttribute *> trail(0);
        if (singlePath)
        {
            finalAttribute = TokenManager::Get()->ResolvePath(TokenPath(text, '.'), &trail);
        }
        else
        {
            ECBase::ECDynArray<TokenPath> paths(0);
            TokenManager::Get()->ReplaceTokens(text, &paths);
            for (unsigned i = 0; i < paths.size(); ++i)
                TokenManager::Get()->ResolvePath(paths[i], &trail);
        }

        bool failed = false;
        for (unsigned i = 0; i < trail.size(); ++i)
        {
            if (!trail[i] || trail[i] == &g_nullAttribute)
            {
                failed = true;
                break;
            }
            Messages::Observable *owner = GetObservable(trail[i]);
            if (owner && owner != skipOwner)
                Observe(owner);
        }
        resolved = !failed;
        UpdateValue();
    }
}

// FUNCTION: 0x005C7CE0
void SmartData::TokenStringObserver::Refresh()
{
    Resolve(0);
}

// FUNCTION: 0x005C7CF0
void SmartData::TokenStringObserver::Update(float dt)
{
    if (!s_updateEnabled || !dirty)
    {
        return;
    }
    float zero = 0.0f;
    if (delay > zero)
    {
        elapsed = elapsed + dt;
        if (!(delay <= elapsed))
        {
            return;
        }
        elapsed = zero;
    }
    if (!resolved)
    {
        Resolve(0);
        dirty = false;
        return;
    }
    UpdateValue();
    dirty = false;
}
