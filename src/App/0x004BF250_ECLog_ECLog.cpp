#include "ECLog.h"
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "ECFileAccess/FileAccess.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
namespace Multithreading {

}

namespace ECFileAccess {

}


// FUNCTION: 0x004BF250
ECLog::~ECLog()
{
    if (file != 0) {
        file->Flush();
        delete file;
        file = 0;
    }
    if (lock != 0) {
        delete lock;
        lock = 0;
    }
}
