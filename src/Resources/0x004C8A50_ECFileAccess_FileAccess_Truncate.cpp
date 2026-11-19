#include <windows.h>

namespace ECFileAccess {
class FileAccess {
public:
    FileAccess(void* path, unsigned int access, unsigned int disposition, int accessHint);
    ~FileAccess();
    int unk0;
    void* handle;
    int pad[0x10];
    int Truncate();
};
}

// FUNCTION: 0x004C8A50
int ECFileAccess::FileAccess::Truncate()
{
    DWORD result = 0xffffffff;
    HANDLE hFile = (HANDLE)handle;
    if (hFile != INVALID_HANDLE_VALUE) {
        result = SetEndOfFile(hFile);
    }
    return result;
}
