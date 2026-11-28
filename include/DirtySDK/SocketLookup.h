#pragma once

#include <windows.h>

namespace DirtySDK
{

struct SocketLookupRec
{
    int status;
    unsigned int address;
    int(__cdecl *done)(SocketLookupRec *);
    void(__cdecl *release)(SocketLookupRec *);
    char name[64];
    int unk50;
    LONG owner;
    int unk58;
};

} // namespace DirtySDK
