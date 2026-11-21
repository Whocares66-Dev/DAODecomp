#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    ~wstring();
    int pad[7];
};
}

namespace Multithreading {

}

namespace ECFileAccess {
class FileAccess {
public:
    virtual ~FileAccess();
    bool Flush();
};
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
