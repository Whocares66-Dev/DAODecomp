#include "SmartData/TokenStringObserver.h"
#include "Messages/Observer.h"
#include "SmartData/NullAttribute.h"
#include "SmartData/TokenManager.h"
#include "SmartData/TokenStringReplacer.h"
#include "ECBase/ECDynArray.h"

unsigned char g_tokenStringObserverFlag = 1;

// Removing a pointer element does not throw. VC8 keeps only the base's unwind
// state in the destructor.
template <> void __declspec(nothrow) ECBase::ECDynArray<void *>::RemoveValue(void *const &);

typedef std::vector<SmartData::IAttribute *> AttributePointers;

typedef std::vector<SmartData::TokenPath> TokenPaths;
// FUNCTION: 0x005C7860 ECBase::ECDynArray<SmartData::TokenPath>::~ECDynArray
template <> ECBase::ECDynArray<SmartData::TokenPath>::~ECDynArray()
{
}

static __forceinline void **GetObserverSlot(std::vector<void *> &observers, unsigned index)
{
    if (index < observers.size())
    {
        return &observers[index];
    }
    return 0;
}

bool SmartData::TokenStringObserver::s_updateEnabled = true;

ECBase::ECDynArray<void *> SmartData::TokenStringObserver::s_all(0);

// Built at startup (0x00AD00E0) right after SmartData::TokenStringObserver::s_all (0x00C32628).
#pragma bss_seg(push, ".bss$etv")
static ECBase::ECString s_emptyTokenValue;
#pragma bss_seg(pop)

// FUNCTION: 0x00AD00E0 `dynamic initializer for 's_emptyTokenValue''
// FUNCTION: 0x00AD6300 `dynamic atexit destructor for 's_emptyTokenValue''
