#include "CTlkTable.h"
#include "ECResMan/ResMan.h"
#include "Resource.h"

extern int DAT_00AF0464;

// FUNCTION: 0x004E45D0
TlkFile::TlkFile(ECBase::ECString name) : data(0), size(0)
{
    fileName = name;
}

// FUNCTION: 0x004E46E0
TlkFile* TlkFile::Create(ECBase::ECString path)
{
    TlkFile* result = 0;
    Resource* res = ECResMan::Manager()->FindResource(&(path + ".tlk"), DAT_00AF0464, (void*)0, false);
    if (res != 0 && res->UpdateLoadState() == 2) {
        result = new TlkFile(path);
        int length = res->length;
        result->data = res->GetBuffer();
        result->size = length;
    }
    return result;
}
