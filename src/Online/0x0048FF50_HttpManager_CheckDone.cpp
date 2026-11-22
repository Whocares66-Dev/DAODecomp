#include <windows.h>

__declspec(nothrow) void __cdecl operator delete(void*);
struct TempStr {
    int pad0;
    union {
        int ptr;
        char buf[16];
    } bx;
    int size;
    unsigned cap;
    const wchar_t* c_str() const { return cap >= 16 ? (const wchar_t*)bx.ptr : (const wchar_t*)&bx; }
    ~TempStr() throw()
    {
        if (cap >= 16) {
            operator delete((void*)bx.ptr);
        }
        cap = 0xf;
        size = 0;
        bx.buf[0] = 0;
    }
};

namespace std {
struct wstring {
    int pad0;
    union {
        int ptr;
        char buf[16];
    } bx;
    int size14;
    int cap18;
    wstring();
    ~wstring();
    TempStr FUN_004C3AE0();
};
}

namespace DirtySDK {
int ProtoHttpStatus(int proto, int a, int b, int c);
}

namespace ECBase {
namespace ECString {
void __cdecl Format(void* dest, unsigned short* format, ...);
}
}

namespace Stub {
void NoOp(int z, const wchar_t* p);
}

class HttpManager {
public:
    int proto;  // +0x00
    int unk4;
    int unk8;
    int tick;
    int unk10[4];
    int field20;
    unsigned char flag24;
    unsigned char flag25;
    char pad26[0x22];
    int field48;
    int unk4c;
    int unk50;
    static int __stdcall CheckDone(void* self, void* label);
};

// FUNCTION: 0x0048FF50
int __stdcall HttpManager::CheckDone(void* self, void* label)
{
    std::wstring msg;
    int result = DirtySDK::ProtoHttpStatus(*(int*)self, 0x646f6e65, 0, 0);
    if (result == 0) {
        return 0;
    }
    int code = DirtySDK::ProtoHttpStatus(*(int*)self, 0x636f6465, 0, 0);
    switch ((code / 100) * 100) {
    case 200:
        ECBase::ECString::Format(&msg, (unsigned short*)L"%s: success (%d)", label, code);
        Stub::NoOp(0, msg.FUN_004C3AE0().c_str());
        break;
    case 400:
        ECBase::ECString::Format(&msg, (unsigned short*)L"%s: client error %d", label, code);
        Stub::NoOp(0, msg.FUN_004C3AE0().c_str());
        break;
    case 500:
        ECBase::ECString::Format(&msg, (unsigned short*)L"%s: server error %d", label, code);
        Stub::NoOp(0, msg.FUN_004C3AE0().c_str());
        break;
    default:
        ECBase::ECString::Format(&msg, (unsigned short*)L"%s: unexpected result code %d", label, code);
        Stub::NoOp(0, msg.FUN_004C3AE0().c_str());
        break;
    }
    return result;
}


