#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "ECFileAccess/FileAccess.h"  // verified class header (tools/adopt.py)
namespace std {

}

namespace Multithreading {

}

namespace ECFileAccess {

}

class ECLog {
public:
    ~ECLog();
    std::wstring logName;
    std::wstring logFolder;
    ECFileAccess::FileAccess* file;
    char pad1[0x880 - 0x3C];
    Multithreading::Mutex* lock;
};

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
