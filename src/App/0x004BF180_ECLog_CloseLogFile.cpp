#include "ECLog.h"
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "ECFileAccess/FileAccess.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace ECFileAccess {

}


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
