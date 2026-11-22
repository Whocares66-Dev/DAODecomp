#include <windows.h>
// Use the shared wide string with the inline buffer visible to VC8 /GS.
#define STDWSTRING_GS_BUFFER
#include "StdWString.h"
#undef STDWSTRING_GS_BUFFER

// FileAccess.h also supplies a partial wide string for standalone users.
// Keep its FileAccess declarations bound to the shared string above.
namespace ECFileAccess { namespace FileAccessStd = ::std; }
#define std FileAccessStd
#include "ECFileAccess/FileAccess.h"
#undef std
// Complete the File interface used to retrieve the profile root.
#define ReadTemplates(...) IsRootBlockValid(); void GetRootRef(void*); bool ReadTemplates(__VA_ARGS__)
#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)

#undef ReadTemplates



void* operator_new(unsigned int size);
void operator_delete(void* p);

namespace Gff4 {
class BlockRef {
public:
    int a;
    int pad[2];
    void GetRawDword(unsigned int id, unsigned int* out);
    std::wstring GetStringById(unsigned int id, const std::wstring& defaultValue);
};
}

namespace EngineServices {
int GetBuildVersion();
}

class Stub {
public:
    void GetDword_0x0();
};

class OnlineFeatures {
public:
    unsigned char LoadProfileFile(ECFileAccess::FileAccess* file, int a2);
    unsigned char LoadProfile(void* root, void* name, unsigned char useDefault);
private:
    char pad0[0x6B90];
    unsigned char unk6B90;
    char pad1[0x6F10 - 0x6B91];
    Gff4::RootedFile* file6F10;
};


// FUNCTION: 0x00481030
unsigned char OnlineFeatures::LoadProfileFile(ECFileAccess::FileAccess* file, int a2)
{
    if (file->handle != INVALID_HANDLE_VALUE) {
    Gff4::RootedFile* old = (Gff4::RootedFile*)file6F10;
    if (old != 0) {
        old->~RootedFile();
        operator_delete(old);
        file6F10 = 0;
    }
    unsigned int size = file->Size();
    if (!file->Size()) return 0;
    void* buf = operator_new(size);
    if (file->Read(buf, 1, size) == size) {
        Gff4::RootedFile* rf = new Gff4::RootedFile();
        file6F10 = rf;
        if (!rf) return 0;
        if (!rf->Load(buf, size)) {
            Gff4::RootedFile* old = (Gff4::RootedFile*)file6F10;
            if (old) { old->~RootedFile(); operator_delete(old); file6F10 = 0; }
            return 0;
        }
        if (!file6F10->IsRootBlockValid()) {
            Gff4::RootedFile* old = (Gff4::RootedFile*)file6F10;
            if (old) { old->~RootedFile(); operator_delete(old); file6F10 = 0; }
            return 0;
        }
        Gff4::BlockRef ref;
        file6F10->GetRootRef(&ref);
        if (ref.a) {
            if (EngineServices::GetBuildVersion())
                ((Stub*)EngineServices::GetBuildVersion())->GetDword_0x0();
            unsigned int value = 0;
            ref.GetRawDword(26000, &value);
            std::wstring name = ref.GetStringById(0x6592, std::wstring());
            LoadProfile(&ref, &name, 1);
        }
    }
    if (buf) operator_delete(buf);
    unk6B90 = 1;
    return 1;
    }
    return 0;
}
