#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "ECFileAccess/FileAccess.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace ECFileAccess {

}

class ECLog {
public:
    void SetChannelEnabled(unsigned short channel, bool enabled);
    void DisableChannel(unsigned short channel);
    void CloseLogFile();
    char pad0[0x38];
    ECFileAccess::FileAccess* file;
    char pad1[0x880 - 0x3C];
    Multithreading::Mutex* lock;
};

// FUNCTION: 0x004BF180
void ECLog::CloseLogFile()
{
    lock->Lock(-1);
    if (file != 0) {
        delete file;
        file = 0;
    }
    lock->Unlock();
}
