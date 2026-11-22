// Candidate for 0x00490DE0 HttpManager::UpdateDownload. Check: python tools/daocheck.py <this file>

#include <windows.h>
#include <string.h>

void* __cdecl operator_new(unsigned int size);
void __cdecl operator_delete(void* p);

namespace std {
class string {
public:
    int hdr;
    union { char* ptr; char buf[16]; } storage;
    int size;
    unsigned int capacity;
    std::string() { capacity = 0xf; size = 0; storage.buf[0] = 0; }
    char* c_str() { return capacity >= 0x10 ? storage.ptr : storage.buf; }
    ~string() {
        if (capacity >= 0x10) {
            operator_delete(storage.ptr);
        }
        capacity = 15;
        size = 0;
        storage.buf[0] = 0;
    }
};
class wstring {
public:
    int hdr;
    union { wchar_t* ptr; wchar_t buf[8]; } storage;
    int size;
    unsigned int capacity;
    wstring(const char* text);
    wstring();
    ~wstring();
    string FUN_004C3AE0();
};
}

namespace ECBase {
class ECString {
public:
    static void __cdecl Format(void* dest, unsigned short* format, ...);
};
}

struct ProtoHttpRef;
namespace DirtySDK {
void ProtoHttpUpdate(ProtoHttpRef* proto);
int ProtoHttpRecv(ProtoHttpRef* proto, void* buf, int a, int b);
}

namespace Stub {
void __cdecl NoOp(int zero, void* p);
}

class HttpManager {
public:
    ProtoHttpRef* proto;
    int unk4;
    int unk8;
    DWORD tick;
    int unk10[4];
    int field20;
    unsigned char flag24;
    unsigned char flag25;
    char name[32];
    char pad46[2];
    int field48;
    int unk4c;
    int unk50;

    void UpdateDownload();
    void QueueResponse(void* body, int length);
};

// FUNCTION: 0x00490DE0
void HttpManager::UpdateDownload()
{
    if (unk50 == 1) {
        std::wstring label(name);
        std::wstring text;
        DirtySDK::ProtoHttpUpdate(proto);
        char recv[0x400];
        int n = DirtySDK::ProtoHttpRecv(proto, recv, 1, 0x400);
        while (n > 0) {
            char* dst;
            if (unk4c == 0) {
                dst = (char*)operator_new(n + 1);
                memset(dst, 0, n + 1);
                strncpy(dst, recv, n);
            } else {
                dst = (char*)operator_new(unk8 + n + 1);
                memset(dst, 0, unk8 + n + 1);
                strncpy(dst, (char*)unk4c, unk8);
                strncat(dst + unk8, recv, n);
                if (unk4c != 0) {
                    operator_delete((void*)unk4c);
                    unk4c = 0;
                }
            }
            unk8 += n;
            wchar_t* labelText = label.storage.ptr;
            unk4c = (int)dst;
            if (label.capacity < 8) {
                labelText = label.storage.buf;
            }
            ECBase::ECString::Format(&text, (unsigned short*)L"%s: http response - length(%d)\n", labelText, n);
            Stub::NoOp(0, text.FUN_004C3AE0().c_str());
            Stub::NoOp(0, recv);
            n = DirtySDK::ProtoHttpRecv(proto, recv, 1, 0x400);
        }
        if (n < 0 && n != -3) {
            int elapsed = (int)(GetTickCount() - tick);
            wchar_t* labelText = label.storage.ptr;
            if (label.capacity < 8) {
                labelText = label.storage.buf;
            }
            ECBase::ECString::Format(&text, (unsigned short*)L"%s: download complete (%d bytes)", labelText, unk8);
            Stub::NoOp(0, text.FUN_004C3AE0().c_str());
            wchar_t* labelText2 = label.storage.ptr;
            if (label.capacity < 8) {
                labelText2 = label.storage.buf;
            }
            int bytes = unk8;
            float secs = (float)elapsed;
            ECBase::ECString::Format(&text, (unsigned short*)L"%s: download time: %d bytes in %.2f seconds (%.3f k/sec)",
                                     labelText2, bytes, (double)secs / 1000.0,
                                     ((double)bytes * 1000.0) / ((double)secs * 1024.0));
            Stub::NoOp(0, text.FUN_004C3AE0().c_str());
            QueueResponse((void*)unk4c, unk8);
            unk8 = 0;
            unk10[1] = 0;
            unk10[3] = 0;
            unk10[2] = 0;
            if (unk10[0] != 0) {
                operator_delete((void*)unk10[0]);
                unk10[0] = 0;
            }
            unk4 = 0;
            tick = 0;
            if (unk4c != 0) {
                operator_delete((void*)unk4c);
                unk4c = 0;
            }
            unk50 = 0;
        }
    }
}
