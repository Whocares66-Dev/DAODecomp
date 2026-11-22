// Preserve Resources' verified legacy string declaration alongside the VC8 alias.
#define wstring ECStringWString
#include "ECBase/ECString.h"
#undef wstring
// Resources also declares a legacy ECString dependency unused by this function.
#define ECString ResourcesECString
#include "Resources.h"
#undef ECString

extern int DAT_00af046c;

struct DlgData {
    void* data;
    unsigned int size;
};

class Conversation {
public:
    std::wstring name;
    Resources resourceHandle;
    DlgData dlg;
    unsigned int ownerId;
    unsigned int otherId;
    char pad0[0x90 - 0x30];
    int passedLineCount;
    bool HasConvHeader();
    bool Open(unsigned int ownerId, unsigned int otherId, void* dlgName);
};

// FUNCTION: 0x007EF310
bool Conversation::Open(unsigned int ownerId, unsigned int otherId, void* dlgName)
{
    if (*(int*)((char*)dlgName + 0x14) == 0)
        return false;
    this->ownerId = ownerId;
    passedLineCount = 0;
    this->otherId = otherId;
    name = *(std::wstring*)dlgName;
    if (reinterpret_cast<ECBase::ECString*>(this)->Find(L".dlg", 0) < 0)
        name.append(L".dlg");
    resourceHandle = Resources::Find(this, DAT_00af046c);
    if (resourceHandle.resource != 0) {
        unsigned int uVar2 = resourceHandle.Size();
        DlgData* d = &dlg;
        d->data = resourceHandle.Data();
        d->size = uVar2;
        return reinterpret_cast<Conversation*>(d)->HasConvHeader();
    }
    return false;
}
