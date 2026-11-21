#include <string.h>

struct Logger {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void Log(int level, const char* format, ...);
};
extern Logger* DAT_00C1D9E8;

struct FeslCallback {
    struct {
        int unk0, unk4, unk8, unkC, unk10;
    } prefix;
    int unk14;
};

struct ErrorCase {
    int code;
    int unk4;
    char payload[16];
    FeslCallback unk18;
    FeslCallback callback;
    unsigned size;
};

class ErrorQueue {
public:
    bool AddNewErrorCase(int code, FeslCallback callback, const void* payload, volatile unsigned size);

    int count;
    ErrorCase cases[10];
};

// FUNCTION: 0x00420F30
bool ErrorQueue::AddNewErrorCase(int code, FeslCallback callback, const void* payload, volatile unsigned size) {
    if (count == -1)
        count = 0;
    if (count < 10) {
        cases[count].code = code;
        FeslCallback& dest = cases[count].callback;
        dest.prefix = callback.prefix;
        unsigned requested = size;
        dest.unk14 = callback.unk14;
        unsigned length = requested;
        if (requested > 16) {
            length = 16;
            DAT_00C1D9E8->Log(0, "ErrorQueue::AddNewErrorCase exceeded max payload size, payload truncated from %d down to %d bytes\n", requested, 16);
        }
        cases[count].size = length;
        memcpy(cases[count].payload, payload, length);
        ++count;
        return true;
    }
    return false;
}
