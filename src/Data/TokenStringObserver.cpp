#include "PCH/DataPCH.h"
#include <limits>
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

#pragma bss_seg(push, ".bss$inf1")
static float DAT_00c32620 = std::numeric_limits<float>::infinity();
#pragma bss_seg(pop)

#pragma bss_seg(push, ".bss$inf2")
static double DAT_00c32618 = std::numeric_limits<double>::infinity();
#pragma bss_seg(pop)

// FUNCTION: 0x00AD00A0 `dynamic initializer for 'DAT_00c32620''
// FUNCTION: 0x00AD00B0 `dynamic initializer for 'DAT_00c32618''
// FUNCTION: 0x00AD00E0 `dynamic initializer for 's_emptyTokenValue''
// FUNCTION: 0x00AD6300 `dynamic atexit destructor for 's_emptyTokenValue''
