#include <windows.h>
#include <shlobj.h>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

namespace std {
template<> basic_string<unsigned short>& basic_string<unsigned short>::append(const unsigned short*);
}

class Stub {
public:
    static bool ReturnFalse();
};

class EngineServices {
public:
    static void* Get();
    static void* GetLog();
};

class ECLog {
public:
    static void Log(void* log, const wchar_t* file, int line, unsigned short level, const wchar_t* fmt, ...);
};

class DADM {
public:
    bool QueueStartServiceTask();
    bool Initialize(bool a, bool b, bool c, bool d, bool e);
    int unk0;
    unsigned int unk4;
    char pad8[0xc];
    unsigned int unk14;
    unsigned int unk18;
    int unk1C;
    char pad20[0x188 - 0x20];
    int unk188;
};

// FUNCTION: 0x004A5790
bool DADM::Initialize(bool a, bool b, bool c, bool d, bool e)
{
    WSADATA wsa;
    wchar_t path[260];
    unsigned char* self = (unsigned char*)this;
    *(unsigned char*)(self + 0x15a) = a;
    *(unsigned char*)(self + 0x15b) = b;
    *(unsigned char*)(self + 0x15c) = c;
    *(unsigned char*)(self + 0x15d) = d;
    *(unsigned char*)(self + 0x15e) = e;
    *(unsigned char*)(self + 0x15f) = 0;
    if (*(int*)(self + 0x1c) == 1) {
        if (QueueStartServiceTask()) {
            if (!Stub::ReturnFalse()) {
                if (EngineServices::Get())
                    ECLog::Log(EngineServices::GetLog(), L".\\DADM.cpp", 0x168, 0xe, L"Service was started!");
            }
        } else {
            if (!Stub::ReturnFalse()) {
                if (EngineServices::Get())
                    ECLog::Log(EngineServices::GetLog(), L".\\DADM.cpp", 0x16c, 0xe, L"Service was not started!");
            }
            unk188++;
        }
        if (WSAStartup(0x202, &wsa) != 0) {
            *(int*)(self + 0x1c) = 1;
            if (!Stub::ReturnFalse()) {
                if (EngineServices::Get()) {
                    int err = WSAGetLastError();
                    ECLog::Log(EngineServices::GetLog(), L".\\DADM.cpp", 0x176, 0xe, L"WSAStarup failed! [%d]", err);
                }
            }
            return false;
        }
        *(int*)(self + 0x1c) = 3;
    }
    if (SHGetFolderPathW(0, 5, 0, 0, path) == 0) {
        ((ECBase::ECString*)this)->Assign(path);
        unsigned int len = unk14;
        unsigned int idx = len - 1;
        wchar_t* ps;
        if (idx <= len) {
            wchar_t* base;
            if (unk18 >= 8)
                base = (wchar_t*)unk4;
            else
                base = (wchar_t*)(&unk4);
            ps = base + idx;
        } else {
            wchar_t* base;
            if (unk18 >= 8)
                base = (wchar_t*)unk4;
            else
                base = (wchar_t*)(&unk4);
            ps = base + len;
        }
        if (*ps != 0x5c)
            ((std::basic_string<unsigned short>*)this)->append((const unsigned short*)L"\\");
        ((std::basic_string<unsigned short>*)this)->append((const unsigned short*)L"BioWare\\Dragon Age");
    }
    return true;
}
