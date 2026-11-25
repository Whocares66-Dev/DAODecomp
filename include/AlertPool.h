#pragma once
#include "NoWinClassMacros.h"
#pragma push_macro("GetClassInfo")
#pragma push_macro("RegisterClass")
#include "Multithreading/Mutex.h"
#pragma pop_macro("RegisterClass")
#pragma pop_macro("GetClassInfo")
#include "ECBase/ECDynArray.h"
class Alert { public: Alert(); virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(int); };

// The alert records: blocks of 0x180-byte Alerts (items), the records handed out (freeList, the first count in use),
// guarded by a mutex; both are ECDynArrays (the constructor 0x00629430 builds them with the count constructor).
class AlertPool {
public:
 ECBase::ECDynArray<void*> items; ECBase::ECDynArray<Alert*> freeList; unsigned int count; Multithreading::Mutex mutex;
 void Release(void**); ~AlertPool(); void ReleaseAll(); bool Grow(unsigned int); Alert* Acquire(); AlertPool(unsigned int); Alert* NewAlert();
};
