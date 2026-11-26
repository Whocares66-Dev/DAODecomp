#include "ECResMan/ResMan.h"
#include "ECBase/ECDynArray.h"
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECResMan {

ResMan* __cdecl Manager();
}

class DADM {
public:
    struct MessageEntry {
        char pad0[0x58];
        int type58;
    };
    void RequestInstall(void* message);
    void StartQueuedInstalls();
    char pad0[0x15d];
    unsigned char active15d;
    char pad1[0x19c - 0x15e];
    ECBase::ECDynArray<MessageEntry*> messages;
};

// FUNCTION: 0x004A84F0
void DADM::StartQueuedInstalls()
{
    if (active15d == 0)
        return;
    if (ECResMan::Manager() == 0)
        return;
    if (*(int*)ECResMan::Manager() > 0)
        return;
    for (unsigned int index = 0; index < messages.size(); ++index) {
        if (messages[index]->type58 == 0xc) {
            if (ECResMan::Manager() == 0)
                return;
            if (*(int*)ECResMan::Manager() > 0)
                return;
            RequestInstall(*(void**)messages.At(index));
        }
    }
}
