#define DAO_EXTERNAL_WSTRING_OPERATIONS
#include "ECBase/ECString.h"
#undef DAO_EXTERNAL_WSTRING_OPERATIONS
#include "ResRef.h"

namespace ECBase {
template<class T>
class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;

    __forceinline unsigned size() const { return first == 0 ? 0 : unsigned(last - first); }
};
}

__forceinline ECBase::ECString::~ECString() {}

namespace Gff4 {
class Block {
public:
    bool FindChild(unsigned, Block**);
};

struct Handle;
class BlockRef {
public:
    Block* block;
    unsigned unk4;
    __forceinline BlockRef() {}
    Handle GetGenericListField(unsigned);
    Handle GetStructListField(unsigned);
    BlockRef GetGenericListElement(unsigned);
    Handle GetStructListElement(unsigned);
    unsigned GetListCount();
    unsigned* ReadDword(unsigned*);
    const wchar_t* GetWideStringPointer(unsigned, const wchar_t* const&);
    void RemoveListElement(unsigned);
    void ResizeList(unsigned);
    void NewStructBlock(unsigned);
    Handle ResolveStruct();
    void SetWideString(int, const wchar_t* const&);

    __forceinline void ResolveGeneric(Handle& result);
};

struct Handle : BlockRef {
    unsigned offset;
    __forceinline Handle& operator=(const Handle& source) {
        Block* sourceBlock = source.block;
        unsigned sourceOffset = source.unk4;
        unsigned sourceType = source.offset;
        block = sourceBlock;
        unk4 = sourceOffset;
        offset = sourceType;
        return *this;
    }
};

__forceinline void BlockRef::ResolveGeneric(Handle& result) {
    Block* child = 0;
    unsigned flags, value;
    if (block->FindChild(unk4 + 4, &child) && (static_cast<unsigned char>(*ReadDword(&flags) >> 30) & 1)) {
        unsigned fieldType = (*ReadDword(&value) &= 0xbfffffff);
        result.block = child;
        result.offset = fieldType;
    } else {
        result.block = 0;
        result.offset = 0;
    }
}
}

class SaveGame {
public:
    static unsigned s_areaTemplate;
    Gff4::Handle GetRootStruct();
    Gff4::Handle GetAreaStruct(const std::wstring&, bool);
};

class CCArea {
public:
    char pad0[0x80];
    ResRef resRef;
    __forceinline ResRef GetResRef() const { return resRef; }
};

class CClientExoApp {
public:
    char pad0[0x14c];
    SaveGame* saveGame;
    CCArea* GetAreaById(unsigned);
};
extern CClientExoApp* g_clientExoApp;

class CSAreaList {
public:
    struct Entry {
        unsigned id;
        int pad4[17];
    };
    int pad0[0x2d];
    ECBase::ECDynArray<Entry> entries;
    int updateCursor;
    int buildCursor;
    void PrepareSaveStructs();
};

// FUNCTION: 0x006FB3A0
void CSAreaList::PrepareSaveStructs()
{
    using Gff4::BlockRef;
    using Gff4::Handle;
    using ECBase::ECString;
    buildCursor = 0;
    SaveGame* saveGame = g_clientExoApp->saveGame;
    Handle root = saveGame->GetRootStruct();
    Handle genericList = root.GetGenericListField(0x3e81);
    Handle structList = root.GetStructListField(0x3e81);
    std::vector<std::wstring> saved(0);
    std::vector<std::wstring> added(0);
    for (unsigned i = 0, offset = 0; i < entries.size(); ++i, offset += sizeof(Entry)) {
        Entry* entry = i < entries.size()
            ? reinterpret_cast<Entry*>(reinterpret_cast<char*>(entries.first) + offset)
            : &ECBase::ECDynArray<Entry>::s_default;
        CCArea* area = g_clientExoApp->GetAreaById(entry->id);
        if (area) {
            std::wstring name(area->GetResRef().ToCString());
            SaveGame* currentSave = g_clientExoApp->saveGame;
            if (currentSave->GetAreaStruct(name, false).block)
                saved.push_back(name);
            else
                added.push_back(name);
        }
    }

    unsigned savedCount = saved.size();
    unsigned addedCount = added.size();
    for (unsigned i = 0; i < savedCount; ++i) {
        ECString name(i < saved.size() ? saved[i] : ECBase::ECDynArray<ECString>::s_default.textref());
        if (genericList.block) {
            unsigned j = 0;
            if (j < genericList.GetListCount()) {
                Handle record;
                record.unk4 = 0;
                do {
                    BlockRef element = genericList.GetGenericListElement(j);
                    element.ResolveGeneric(record);
                    if (record.block && name == record.GetWideStringPointer(1, 0)) {
                        genericList.RemoveListElement(j);
                        --j;
                    }
                } while (++j < genericList.GetListCount());
            }
        } else if (structList.block) {
            for (unsigned j = 0; j < structList.GetListCount(); ++j) {
                Handle record = structList.GetStructListElement(j);
                if (record.block && name == record.GetWideStringPointer(1, 0)) {
                    structList.RemoveListElement(j);
                    --j;
                }
            }
        }
    }

    unsigned start = 0;
    if (genericList.block) {
        start = genericList.GetListCount();
        genericList.ResizeList(genericList.GetListCount() + addedCount + savedCount);
    } else if (structList.block) {
        start = structList.GetListCount();
        structList.ResizeList(structList.GetListCount() + addedCount + savedCount);
    }
    for (unsigned i = 0, offset = 0; i < entries.size(); ++i, offset += sizeof(Entry)) {
        Entry* entry = i < entries.size()
            ? reinterpret_cast<Entry*>(reinterpret_cast<char*>(entries.first) + offset)
            : &ECBase::ECDynArray<Entry>::s_default;
        CCArea* area = g_clientExoApp->GetAreaById(entry->id);
        if (area) {
            Handle record;
            record.block = 0;
            record.unk4 = 0;
            record.offset = 0;
            if (genericList.block) {
                BlockRef element = genericList.GetGenericListElement(start + i);
                element.NewStructBlock(SaveGame::s_areaTemplate);
                record = element.ResolveStruct();
            } else if (structList.block) {
                record = structList.GetStructListElement(start + i);
            }
            std::wstring name(area->GetResRef().ToCString());
            record.SetWideString(1, name.c_str());
        }
    }
}
