// Candidate for 0x004E46E0 TlkFile::Create.
#include "ECBase/ECString.h"



class Resource {
public:
    char pad0[0x30];
    int length;
    int UpdateLoadState();
    void* GetBuffer();
};

namespace ECResMan {
class ResMan {
public:
    Resource* FindResource(ECBase::ECString* name, int type, int arg3, bool wait);
};
ResMan* __cdecl Manager();
}

extern int DAT_00AF0464;

class TlkFile {
public:
    int unk0;
    int unk4;
    ECBase::ECString fileName;
    TlkFile(ECBase::ECString name);
    static TlkFile* __stdcall Create(ECBase::ECString path);
};

// FUNCTION: 0x004E46E0
TlkFile* __stdcall TlkFile::Create(ECBase::ECString path)
{
    int zero = 0;
    TlkFile* result = 0;
    Resource* res;
    res = ECResMan::Manager()->FindResource(&(path + ".tlk"), DAT_00AF0464, zero, (bool)zero);
    if (res != 0 && res->UpdateLoadState() == 2) {
        result = new TlkFile(path);
        int len = res->length;
        void* buf = res->GetBuffer();
        result->unk0 = (int)buf;
        result->unk4 = len;
    }
    return result;
}
