#include "PCH/DataPCH.h"
#include "Math/MathEpsilon.h"
#include "Math/MathPi.h"
#include "Math/Vector3f.h"
#include "Math/Matrix4x4f.h"
#include "Messages/Message.h"
#include "SmartData/NullAttribute.h"
#include "SmartData/TokenManager.h"
#include "SmartData/TokenStringNotifier.h"
#include "MessageRegistry.h"

unsigned char g_tokenStringObserverFlag = 1;

// Removing a pointer element does not throw. VC8 keeps only the base's unwind
// state in the destructor.
template <> void __declspec(nothrow) ECBase::ECDynArray<void *>::RemoveValue(void *const &);

typedef std::vector<SmartData::IAttribute *> AttributePointers;

typedef std::vector<SmartData::TokenPath> TokenPaths;

bool SmartData::TokenStringObserver::s_updateEnabled = true;

ECBase::ECDynArray<void *> SmartData::TokenStringObserver::s_all(0);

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
    g_tokenStringObserverFlag = 1;
}

// FUNCTION: 0x005C75A0
void SmartData::TokenStringNotifier::UpdateValue()
{
    Messages::Send(notificationMessage, notificationReceiver);
}

// FUNCTION: 0x005C7660
SmartData::TokenStringObserver::~TokenStringObserver()
{
    void *observer = this;
    s_all.RemoveValue(observer);
    g_tokenStringObserverFlag = 1;
}

// FUNCTION: 0x005C76E0
SmartData::TokenStringNotifier::~TokenStringNotifier()
{
    delete notificationMessage;
}

// FUNCTION: 0x005C7820 SmartData::TokenStringObserver::`scalar deleting destructor'
// FUNCTION: 0x005C7840 SmartData::TokenStringNotifier::`scalar deleting destructor'

// FUNCTION: 0x005C7860 ECBase::ECDynArray<SmartData::TokenPath>::~ECDynArray

// FUNCTION: 0x005C79A0 ECBase::ECDynArray<SmartData::TokenPath>::ECDynArray<SmartData::TokenPath>

// FUNCTION: 0x005C7A20
SmartData::TokenStringObserver::TokenStringObserver(const ECBase::ECString *path, float delayTime)
    : Messages::Observer(), text(*path)
{
    delay = delayTime;
    elapsed = 0.0f;
    resolved = false;
    dirty = false;
    finalAttribute = 0;
    reserved38 = -1;
    singlePath = true;
    void *self = this;
    s_all.push_back(self);
    g_tokenStringObserverFlag = 1;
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
                TokenManager::Get()->Resolve(paths[i], &trail);
        }

        bool failed = false;
        for (unsigned i = 0; i < trail.size(); ++i)
        {
            if (!trail[i] || trail[i] == &g_nullAttribute)
            {
                failed = true;
                break;
            }
            Messages::Observable *owner = trail[i]->GetObservable();
            if (owner && owner != skipOwner)
                Observe(owner);
        }
        resolved = !failed;
        UpdateValue();
    }
}

// FUNCTION: 0x005C7CB0
SmartData::TokenStringNotifier::TokenStringNotifier(const ECBase::ECString &path, Messages::Message *message,
                                                    Messages::MessageReceiver *receiver)
    : TokenStringObserver(&path, 0.0f)
{
    notificationMessage = message;
    notificationReceiver = receiver;
}

// FUNCTION: 0x005C7CE0
void SmartData::TokenStringObserver::Refresh()
{
    Resolve(0);
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void SmartData::TokenStringObserver::UpdateValue()
{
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

// FUNCTION: 0x00AD00C0 `dynamic initializer for 'SmartData::TokenStringObserver::s_all''
// FUNCTION: 0x00AD00E0 `dynamic initializer for 'ECBase::ECDynArray<SmartData::TokenPath>::s_default''
// FUNCTION: 0x00AD6300 `dynamic atexit destructor for 'ECBase::ECDynArray<SmartData::TokenPath>::s_default''
// FUNCTION: 0x00AD6310 `dynamic atexit destructor for 'SmartData::TokenStringObserver::s_all''
