#include <stddef.h>
#include "OC3Ent/Face/FxString.h"
#include "OC3Ent/Face/FxRefString.h"
#include "OC3Ent/Face/FxName.h"

struct FxTicker {
    int unk0;
    int mode;

    __forceinline bool IsSaving() const {
        if (mode == 4) return true;
        if (mode == 2) return true;
        if (mode == 3) return true;
        return false;
    }

    unsigned short FUN_00A0F520(const char*, unsigned, unsigned short);
    int FUN_00A0F010(OC3Ent::Face::FxString*);
    void FUN_00A0E350(int*);
    void* FUN_00A0E250(int);
};

namespace OC3Ent {
namespace Face {

class FxClass {
public:
    char pad0[16];
    unsigned size;
    unsigned GetDword_0x10();
};

struct FxNameListNode {
    FxRefString* value;
    FxNameListNode* next;
    FxNameListNode* prev;
};

}
}

using namespace OC3Ent::Face;

struct FxTable { bool FUN_00A09390(const char*); };
struct FUN_00A08C30_this { void Remove(FxRefString**); };
extern FxTable DAT_00C3FD30;
extern FUN_00A08C30_this* DAT_00C3FD28;

static __forceinline const char* GetCString(FxString& s) {
    if (!s.buf.data) {
        FxArrayBase<char> temp(16);
        s.buf.Swap(temp);
    }
    s.buf.data[s.buf.length] = 0;
    return s.buf.data;
}

static __forceinline void ReleaseName(FxName* name, FxRefString* value, FxRefString*& key) {
    key = value;
    if (value && value->unk4 == 1) {
        const char* str = GetCString(value->string);
        DAT_00C3FD30.FUN_00A09390(str);
        DAT_00C3FD28->Remove(&key);
        name->entry = 0;
    }
    if (--value->unk4 == 0) {
        unsigned size = value->vf00()->GetDword_0x10();
        value->~FxRefString();
        FxFree(value, size);
    }
}

// Serializes an interned FaceFX name, reading older names as strings.
// FUNCTION: 0x00A09630
FxTicker& __cdecl FUN_00A09630(FxTicker& a, FxName& n) {
    FxTicker* archive = &a;
    FxName* name = &n;
    union { FxRefString* key; int index; } loaded;
    union { unsigned version; int index; } serial;

    serial.version = archive->FUN_00A0F520("FxName", 1, 1);
    if (archive->IsSaving()) {
        FxString text;
        if (name->entry)
            text.FUN_00A08CF0(static_cast<FxNameListNode*>(name->entry)->value->string);
        serial.index = archive->FUN_00A0F010(&text);
        archive->FUN_00A0E350(&serial.index);
    } else {
        if (name->entry)
            ReleaseName(name, static_cast<FxNameListNode*>(name->entry)->value, loaded.key);
        if (static_cast<unsigned short>(serial.version) < 1) {
            FxString text;
            text.FUN_00A08E60(archive);
            const char* str = GetCString(text);
            name->FUN_00A09490(str);
        } else {
            loaded.index = -1;
            archive->FUN_00A0E350(&loaded.index);
            name->entry = archive->FUN_00A0E250(loaded.index);
            if (name->entry)
                ++static_cast<FxNameListNode*>(name->entry)->value->unk4;
        }
    }
    return *archive;
}
