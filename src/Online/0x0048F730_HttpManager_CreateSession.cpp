// best attempt, score 4 (0 = match), Claude Haiku 5.5: Score 4: 0 bytes differ, all instructions match. Only remaining issue is a reference-name complaint: the GetTickCount import (0x00ADA208) is reported as "GetTickCount" but the address library name is "kernel32.dll!GetTickCount", which can't be written as a C++ name without faking a namespace. Declared via <windows.h> as usual. Suspect checker's import-name matching, not the code. Layout: proto@0, tick@0xc, field20@0x20.
#include <windows.h>

namespace DirtySDK {
int ProtoHttpCreate(int bufSize);
void ProtoHttpControl(int proto, int opcode, int value, int a, int b);
}

class HttpManager {
public:
    int proto;  // +0x00
    int unk4;
    int unk8;
    DWORD tick;  // +0x0c
    int unk10[4];
    int field20;  // +0x20
    void CreateSession();
};

// FUNCTION: 0x0048F730
void HttpManager::CreateSession()
{
    if (proto == 0) {
        proto = DirtySDK::ProtoHttpCreate(0x2000);
        tick = GetTickCount();
        DirtySDK::ProtoHttpControl(proto, 0x74696d65, 0x61a8, 0, 0);
        DirtySDK::ProtoHttpControl(proto, 0x7370616d, field20, 0, 0);
    }
}
