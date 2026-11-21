#include <stddef.h>
#include "GAcquireInterface.h"  // verified class header (tools/adopt.py)
int __cdecl atexit(void (__cdecl *func)(void));

class GDefaultAcquireInterface : public GAcquireInterface { public:
 virtual ~GDefaultAcquireInterface();
 static GDefaultAcquireInterface* GetDefaultAcquireInterface();
};
// FUNCTION: 0x00417290
GDefaultAcquireInterface* GDefaultAcquireInterface::GetDefaultAcquireInterface() { static GDefaultAcquireInterface s_instance; return &s_instance; }
