#include <windows.h>

void* operator_new(unsigned int size);

namespace ECFileAccess {
class FileAccess {
public:
    bool BeginDirectoryWatch(unsigned int bufferSize);
    int unk0;
    void* handle;
    int pad[0x0c];
    void* bufs[2];
    unsigned int bufferSize;
    int index;
};
}

// FUNCTION: 0x004C8BD0
bool ECFileAccess::FileAccess::BeginDirectoryWatch(unsigned int bufferSize)
{
    bool result = false;
    if (bufs[0] == 0) {
        this->bufferSize = bufferSize;
        bufs[0] = operator_new(bufferSize);
    }
    if (bufs[1] == 0) {
        bufs[1] = operator_new(this->bufferSize);
    }
    int idx = index;
    BOOL ok = ReadDirectoryChangesW(handle, bufs[idx], this->bufferSize, 0, 0x1b, 0,
                                    (LPOVERLAPPED)&pad[0] + idx, 0);
    if (ok) result = true;
    return result;
}
