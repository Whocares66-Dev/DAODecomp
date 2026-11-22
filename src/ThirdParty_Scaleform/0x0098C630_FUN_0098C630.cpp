#include "GRefCountBaseImpl.h"

class GMemory {
public:
    static void __stdcall Free(void*);
};

struct GFxTextParagraphFormat;
struct CallbackTable {
    void* unk0;
    void (__fastcall *unk4)(GFxTextParagraphFormat*, int);
};
struct GFxTextParagraphFormat {
    int unk0[2];
    CallbackTable* unk8;
};

struct Entry;

template<class T> struct GArrayDataBase {
    T* unk0;
    unsigned unk4, unk8;
    void FUN_00986B80(unsigned);
};

struct ScaleformUnknown {
    unsigned short* data;
    unsigned count;
    int unk8;
    GFxTextParagraphFormat* unkC;
    GArrayDataBase<Entry> unk10;
    unsigned unk1C;

    unsigned short* FUN_00984FC0(unsigned);
    int FUN_009850D0();
    unsigned FUN_00985120();
};

unsigned short* ScaleformUnknown::FUN_00984FC0(unsigned index) {
    if (data && index < count)
        return data + index;
    return 0;
}

int ScaleformUnknown::FUN_009850D0() {
    if (count > 0) {
        if (*FUN_00984FC0(count - 1) == 0) return 1;
    }
    return 0;
}

unsigned ScaleformUnknown::FUN_00985120() {
    unsigned length = count;
    if (length > 0 && (unsigned char)FUN_009850D0())
        --length;
    return length;
}

struct Owner {
    ScaleformUnknown* unk0;
};

struct List {
    Owner* unk0;
    unsigned unk4;
    void FUN_0098C2F0(unsigned, Owner&);
};

struct Iterator {
    List* list;
    int index;

    __forceinline bool Valid() const {
        if (!list) return false;
        if (index < 0) return false;
        if (index < (int)list->unk4) return true;
        return false;
    }
};

struct GFxTextAllocator {
    ScaleformUnknown* FUN_0098B930(const ScaleformUnknown*);
};

struct GFxStyledText : GRefCountBaseImpl {
    GFxTextAllocator* unk10;
    List list;

    GFxTextAllocator* FUN_00989E90();
    ScaleformUnknown* FUN_0098C4A0(const ScaleformUnknown*);
    ScaleformUnknown* FUN_0098C630(const Iterator&, const ScaleformUnknown*);
};

// Inserts a copy at the iterator and sets its starting text offset, or appends it at the end.
// FUNCTION: 0x0098C630
ScaleformUnknown* GFxStyledText::FUN_0098C630(const Iterator& it, const ScaleformUnknown* source) {
    if (!it.Valid())
        return FUN_0098C4A0(source);

    unsigned index = it.index;
    unsigned offset = 0;
    if (index > 0) {
        ScaleformUnknown* prev = list.unk0[--index].unk0;
        index = it.index;
        offset = prev->FUN_00985120();
        offset += prev->unk1C;
    }

    Owner temp = { FUN_00989E90()->FUN_0098B930(source) };
    List* paragraphs = &list;
    List* savedList = paragraphs;
    paragraphs->FUN_0098C2F0(index, temp);
    ScaleformUnknown* remaining = static_cast<ScaleformUnknown* volatile&>(temp.unk0);
    if (remaining) {
        GArrayDataBase<Entry>* ranges = &remaining->unk10;
        ranges->FUN_00986B80(0);
        void* mem = ranges->unk0;
        if (mem) GMemory::Free(mem);
        GFxTextParagraphFormat* cb = remaining->unkC;
        if (cb) cb->unk8->unk4(cb, 0);
        GMemory::Free(remaining);
        paragraphs = static_cast<List* volatile&>(savedList);
    }
    ScaleformUnknown* inserted = paragraphs->unk0[index].unk0;
    inserted->unk1C = offset;
    return inserted;
}
