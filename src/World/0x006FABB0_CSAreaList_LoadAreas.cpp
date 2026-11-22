// Candidate for 0x006FABB0 CSAreaList::LoadAreas.

#include "ResRef.h"
#define wstring HeaderWideString
#define throw(...)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef throw
#undef wstring

// Retain the out-of-line game string entry points on the verified standard layout.
namespace std {
class wstring : public basic_string<wchar_t> {
public:
    wstring();
    wstring(const char* text);
    ~wstring();
};
}

namespace Gff4 {
class BlockRef {
public:
    void* a;
    int unk4, offset;
    __declspec(noalias) unsigned GetRawDword(unsigned tag, unsigned* out);
};
}

class SaveGame {
public:
    void GetAreaStruct(Gff4::BlockRef* out, std::wstring* name, char create);
};

class CClientExoApp {
public:
    char pad0[0x14c];
    SaveGame* saveGame;
    unsigned GetAreaById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

namespace ECBase {
template <class T>
class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    int unkC;
    static T s_default;
    __forceinline int size() const { return first == 0 ? 0 : last - first; }
    T* At(unsigned int index);
};
}

namespace SmartData { class Attribute { public: int Get(); }; }

class CCArea {
public:
    CCArea(ResRef r, int zero, unsigned id);
    int Load();
    virtual ~CCArea();
    SmartData::Attribute attr;
    char pad[0x6e8 - 8];
};

void* operator_new(unsigned int size);

class CSAreaList {
public:
    class Entry {
    public:
        int id;
        ResRef ref;
    };

    int pad0[0x2d];
    ECBase::ECDynArray<CSAreaList::Entry> entries;   // 0xb4
    int updateCursor;   // 0xc4
    int buildCursor;    // 0xc8
    char pad1[0xdc - 0xcc];
    unsigned char prcScriptsRan;  // 0xdc

    int LoadAreas();
};

#pragma strict_gs_check(on)
#pragma inline_depth(0)

// FUNCTION: 0x006FABB0
int CSAreaList::LoadAreas()
{
    int count = entries.size();
    int cursor = buildCursor;
    if (cursor >= count) {
        return 1;
    }
    Gff4::BlockRef block;
    ECBase::ECDynArray<Entry>& arr = entries;
    unsigned idx = cursor;
    Entry* e = idx < (unsigned)entries.size() ? &arr.first[idx] : &ECBase::ECDynArray<Entry>::s_default;
    unsigned id = e->id;
    unsigned defaultId;
    (volatile unsigned&)defaultId = id;
    idx = buildCursor;
    e = idx < (unsigned)entries.size() ? &arr.first[idx] : &ECBase::ECDynArray<Entry>::s_default;
    std::wstring name(e->ref.ToCString());
    SaveGame* save = g_clientExoApp->saveGame;
    save->GetAreaStruct(&block, &name, 0);
    if (block.a != 0) {
        id = block.GetRawDword(0x17, &defaultId);
    }
    CCArea* area = (CCArea*)g_clientExoApp->GetAreaById(id);
    if (area != 0) {
        std::wstring msg;
        ECBase::ECString::Format(&msg, (unsigned short*)L"CSAreaList::LoadAreas() Trying to load an already loaded area! %i", id);
        return 0x12;
    }
    area = new CCArea(entries.At(buildCursor)->ref, 0, id);
    if (!area) return 0x12;
    if (!area->Load()) {
        delete area;
        return 0x12;
    }
    int v = area->attr.Get();
    *(int*)entries.At(buildCursor) = v;
    ++buildCursor;
    return 0;
}
