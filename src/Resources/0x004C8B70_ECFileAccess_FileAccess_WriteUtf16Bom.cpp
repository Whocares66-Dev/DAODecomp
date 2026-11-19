#include <windows.h>

namespace ECFileAccess {
class FileAccess {
public:
    int unk0;
    void* handle;
    int pad[0x10];
    unsigned int Tell();
    unsigned int Write(void* buffer, unsigned int elementSize, unsigned int count);
    bool WriteUtf16Bom();
};
}

// FUNCTION: 0x004C8B70
bool ECFileAccess::FileAccess::WriteUtf16Bom()
{
    int bom = 0xfeff;
    if (handle != (void*)0xffffffff) {
        if (Tell() == 0) {
            if (Write(&bom, 2, 1) == 2) {
                return true;
            }
        }
    }
    return false;
}
