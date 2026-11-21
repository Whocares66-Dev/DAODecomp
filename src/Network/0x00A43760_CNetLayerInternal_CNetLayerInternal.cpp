// best attempt, score 8 (0 = match), Claude Haiku 5.5: NAME: 0x00ADA55C ws2_32.dll!3 (closesocket, imported by ordinal 3) cannot be spelled in C++ and the checker wants that ordinal form; the candidate uses `extern int (__stdcall* __imp__closesocket)(unsigned int)` and a local `closeFn` copied from it to force the `mov ebp,[slot]; call ebp` form (a local initialised from `closesocket` is folded to a direct call). Also 0x00ADA5B8 ws2_32.dll!116 (WSACleanup) is flagged the same way, though my WSACleanup from <winsock2.h> compiles to the matching `call [slot]`. Bytes: 0 of 173 differ, score 8, only the two ordinal-name complaints remain. Structure: `unsigned i`, guard `(unsigned)DAT_00B58DE0 > 0` with do/while, ReleaseTables, WSACleanup if winsockStarted, Mutex dtors 0x878 then 0x84c, /GS + EH frame come from the compiler.
#include <winsock2.h>
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)

extern int DAT_00B58DE0;
extern int (__stdcall* __imp__closesocket)(unsigned int);

namespace Multithreading {

}

class CNetLayerBufferPool;

class CNetLayerInternal {
public:
    int winsockStarted;
    unsigned int sockets[8];
    char pad0[0x84c - 0x24];
    Multithreading::Mutex endpointMutex;
    CNetLayerBufferPool* bufferPool;
    char pad1[0x878 - 0x870];
    Multithreading::Mutex resolveMutex;
    ~CNetLayerInternal();
    void ReleaseTables();
};

// FUNCTION: 0x00A43760
CNetLayerInternal::~CNetLayerInternal()
{
    unsigned int i = 0;
    if ((unsigned int)DAT_00B58DE0 > 0) {
        int (__stdcall* closeFn)(unsigned int) = __imp__closesocket;
        do {
            if (sockets[i] != 0xffffffff) {
                closeFn(sockets[i]);
                sockets[i] = 0xffffffff;
            }
            ++i;
        } while (i < (unsigned int)DAT_00B58DE0);
    }
    ReleaseTables();
    if (winsockStarted != 0) {
        WSACleanup();
    }
}
