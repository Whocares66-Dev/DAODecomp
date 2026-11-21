#include <windows.h>

struct PortraitOwner;
namespace SmartData {
class Attribute {
public:
    PortraitOwner* Get();
};
}

namespace Stub {
class Stub {
public:
    float GetFloat_0xC();
};
}

namespace Gff4 {
class BlockRef {
public:
    void* a; unsigned int unk4; unsigned int offset;
    bool HasField(unsigned int id);
    void SetFloat(unsigned int fieldId, float* value);
};
}

class SaveGame {
public:
    Gff4::BlockRef GetPlayerCharCharStruct();
};

class CClientExoApp {
public:
    char pad0[0x14c];
    SaveGame* saveGame;
};
extern CClientExoApp* g_clientExoApp;

struct PortraitOwner {
    char pad0[0x6c]; Stub::Stub unk6c; char pad6d[0x598-0x6d];
    SmartData::Attribute attr598;
};

namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x5c];
    SmartData::Attribute attr5c;
    void SavePortraitSettingsToPlayerChar();
};
}

// FUNCTION: 0x007FECF0
void GUI::GUIPaperdoll::SavePortraitSettingsToPlayerChar()
{
    SmartData::Attribute* a = &attr5c;
    float v;
    volatile int t1;
    volatile int t2;
    if (a->Get() == 0)
        return;
    Gff4::BlockRef local = g_clientExoApp->saveGame->GetPlayerCharCharStruct();
    if (local.a == 0)
        return;
    if (local.HasField(0x3fcc)) {
        void* q = ((PortraitOwner*)a->Get())->attr598.Get();
        local.SetFloat(0x3fcc, (float*)((char*)q + 0x58));
    }
    if (local.HasField(0x3fcd)) {
        void* q = ((PortraitOwner*)a->Get())->attr598.Get();
        local.SetFloat(0x3fcd, (float*)((char*)q + 0x5c));
    }
    if (local.HasField(0x3fd0)) {
        void* q = ((PortraitOwner*)a->Get())->attr598.Get();
        local.SetFloat(0x3fd0, (float*)((char*)q + 0x60));
    }
    if (local.HasField(0x3fd1)) {
        void* q = ((PortraitOwner*)a->Get())->attr598.Get();
        local.SetFloat(0x3fd1, (float*)((char*)q + 0x64));
    }
    if (local.HasField(0x3fd2)) {
        void* q = ((PortraitOwner*)a->Get())->attr598.Get();
        local.SetFloat(0x3fd2, (float*)((char*)q + 0x68));
    }
    if (local.HasField(0x3fce)) {
        v = a->Get()->attr598.Get()->unk6c.GetFloat_0xC();
        local.SetFloat(0x3fce, &v);
    }
    if (local.HasField(0x3fcf)) {
        void* q = ((PortraitOwner*)a->Get())->attr598.Get();
        local.SetFloat(0x3fcf, (float*)((char*)q + 0x7c));
    }
}


