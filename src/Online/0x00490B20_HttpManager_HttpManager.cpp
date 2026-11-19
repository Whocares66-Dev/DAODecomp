#include <string.h>

namespace std {
template<class T> struct vector {
    int pad[4];
    vector(unsigned int count);
    ~vector();
};
struct wstring {
    char data[0x1c];
    wstring(const char* text);
    ~wstring();
    int* FUN_004C3AE0(void* out);
};
}

namespace ECMemory {
void operator_delete(void* p);
}

struct OnlineRec40A {
    int a;
    int b;
    int c;
    int d;
};

struct OnlineRec24 {
    int a;
    int b;
};

class HttpManager {
public:
    int proto;      // +0x00
    int unk4;
    int unk8;
    int tick;       // +0x0c
    int unk10[4];
    int field20;    // +0x20
    unsigned char flag24;
    unsigned char flag25;
    char name[0x20];  // +0x26
    char pad46[2];
    int field48;
    int unk4c;
    int unk50;
    std::vector<OnlineRec40A> queue;   // +0x54
    std::vector<OnlineRec24> records;  // +0x64
    HttpManager();
};

// FUNCTION: 0x00490B20
HttpManager::HttpManager() : queue(0), records(0)
{
    int tmp[7];
    flag24 = 0;
    flag25 = 0;
    unk8 = 0;
    proto = 0;
    unk10[1] = 0;
    field20 = 5;
    unk10[3] = 0;
    unk10[2] = 0;
    unk10[0] = 0;
    unk4 = 0;
    unk50 = 0;
    tick = 0;
    unk4c = 0;
    std::wstring key("Dragon Age : HttpManager");
    int* p = key.FUN_004C3AE0(tmp);
    const char* src;
    if ((unsigned)p[6] >= 0x10) {
        src = (const char*)p[1];
    } else {
        src = (const char*)(p + 1);
    }
    strncpy(name, src, 0x20);
    if ((unsigned)tmp[6] >= 0x10) {
        ECMemory::operator_delete((void*)tmp[1]);
    }
}
