#include <intrin.h>

namespace std {
class string {
public:
    ~string();
    int hdr;
    union {
        int buf[4];
        char* ptr;
    };
    int size;
    unsigned int cap;
};
class wstring {
public:
    wstring();
    ~wstring();
    string FUN_004C3AE0();
    int hdr;
    wchar_t buf[8];
    int size;
    unsigned int cap;
};
}

class Achievement {
public:
    std::wstring name;
    char pad1[0x3C - 0x1C];
    int unk3C;
    char pad2[0x10C - 0x40];
    unsigned char unk10C;
    char pad3[0x10F - 0x10D];
    unsigned char unk10F;
    char pad4[0x124 - 0x110];
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* begin;
    T* end;
    __forceinline unsigned int size() const {
        return begin ? end - begin : 0;
    }
    T* At(unsigned int index);
};

class ECString {
public:
    static void Format(void* dest, unsigned short* format, ...);
};
}

class OnlineFeatures {
public:
    unsigned char UnlockAchievementByIndex(unsigned int index);
    unsigned char SendOnlineRecords(void* data, int count);
    void SendOnlineTelemetry(unsigned int, unsigned int, std::wstring*, int);
private:
    char pad0[0x6EF0];
    ECBase::ECDynArray<Achievement> achievements;
};

__forceinline void CopyName(char (&dstBuffer)[32], const std::string& value) {
    const std::string* s = &value;
    const char* src;
    if (s->cap >= 16) {
        src = s->ptr;
    } else {
        src = (const char*)s->buf;
    }
    char* dst = dstBuffer;
    char c;
    do {
        c = *src++;
        *dst++ = c;
    } while (c);
}

// FUNCTION: 0x0047DAC0
unsigned char OnlineFeatures::UnlockAchievementByIndex(unsigned int index)
{
    char buf[32];
    ECBase::ECDynArray<Achievement>* arr = &achievements;
    if (index < arr->size()) {
        if (arr->At(index)->unk10C != 0) {
            return 1;
        }
        if (arr->At(index)->name.size != 0) {
            arr->At(index)->unk10C = 1;
            arr->At(index)->unk10F = 1;
            _ReadWriteBarrier();
            CopyName(buf, achievements.At(index)->name.FUN_004C3AE0());
            char* record = buf;
            unsigned char sent = SendOnlineRecords(&record, 1);
            if (sent != 0) {
                std::wstring w;
                ECBase::ECString::Format(&w, (unsigned short*)L"%d", achievements.At(index)->unk3C);
                SendOnlineTelemetry(0x47414d45, 0x41434849, &w, 0);
            }
            return sent;
        }
    }
    return 0;
}
