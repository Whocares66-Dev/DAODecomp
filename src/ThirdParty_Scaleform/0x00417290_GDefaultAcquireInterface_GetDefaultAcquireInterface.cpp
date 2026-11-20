#include <stddef.h>
int __cdecl atexit(void (__cdecl *func)(void));
class GAcquireInterface { public:
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10();
 ~GAcquireInterface();
};
class GDefaultAcquireInterface : public GAcquireInterface { public:
 virtual void vf00();
 static GDefaultAcquireInterface* GetDefaultAcquireInterface();
};
// FUNCTION: 0x00417290
GDefaultAcquireInterface* GDefaultAcquireInterface::GetDefaultAcquireInterface() { static GDefaultAcquireInterface s_instance; return &s_instance; }
