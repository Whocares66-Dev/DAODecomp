#include <windows.h>

void operator_delete(void* p);

namespace ECFileAccess {
class FileAccess {
public:
    virtual ~FileAccess();
    void EndDirectoryWatch();
    void* handle;
    int pad[0x0c];
    void* p38;
    void* p3c;
};
}

// FUNCTION: 0x004C8DC0
ECFileAccess::FileAccess::~FileAccess()
{
    EndDirectoryWatch();
    if (handle != (void*)0xffffffff) {
        FlushFileBuffers(handle);
        CloseHandle(handle);
        handle = (void*)0xffffffff;
    }
    if (p38 != 0) {
        operator_delete(p38);
    }
    if (p3c != 0) {
        operator_delete(p3c);
    }
}
