#include <windows.h>

void* operator_new(unsigned int size);
void operator_delete(void* p);

namespace std {
class wstring {
public:
    char pad[28];
    wstring();
    ~wstring();
};
}

namespace ECFileAccess {
class FileAccess {
public:
    int unk0;
    int unk4;
    unsigned int Size();
    DWORD Read(void* buf, unsigned int size, unsigned int count);
};
}

namespace Gff4 {
class File {
public:
    void GetRootRef(void* out);
    bool IsRootBlockValid();
};
class RootedFile {
public:
    char pad[0x34];
    RootedFile();
    ~RootedFile();
    bool Load(const void* data, unsigned int size);
};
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
    Gff4::File* file6F10;
};

// FUNCTION: 0x00481030
unsigned char OnlineFeatures::LoadProfileFile(ECFileAccess::FileAccess* file, int a2)
{
    if (file->unk4 != -1) {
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
        file6F10 = (Gff4::File*)rf;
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
