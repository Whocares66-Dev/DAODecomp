#include <stddef.h>
int __cdecl atexit(void (__cdecl *func)(void));
class GAcquireInterface { public:
 virtual ~GAcquireInterface();
 virtual void TryAcquire();
 virtual void TryAcquire2();
 virtual void TryAcquireCommit();
 virtual void TryAcquireCancel();
};
class GDefaultAcquireInterface : public GAcquireInterface { public:
 virtual ~GDefaultAcquireInterface();
 static GDefaultAcquireInterface* GetDefaultAcquireInterface();
};
// FUNCTION: 0x00417290
GDefaultAcquireInterface* GDefaultAcquireInterface::GetDefaultAcquireInterface() { static GDefaultAcquireInterface s_instance; return &s_instance; }
