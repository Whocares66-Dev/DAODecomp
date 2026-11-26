#include "gfx/GRefCount.h"
#include "GFxStyledText.h"
#include "GFxStyledText.h"  // verified class header (tools/adopt.py)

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

GFxTextAllocator* __fastcall FUN_00989E90(void*);
ScaleformUnknown* __fastcall FUN_0098C4A0(void*, void*, const ScaleformUnknown*);

// Inserts a copy at the iterator and sets its starting text offset, or appends it at the end.

// Supply the forwarding methods absent from the shared class declaration.
// No additional state is needed beyond the verified GFxStyledText layout.
class GFxStyledTextForwarder : public GFxStyledText {
public:
    unsigned FUN_0098C6F0(const char*, unsigned, int, const GFxTextFormat*, const GFxTextParagraphFormat*);
    unsigned FUN_0098D360(const char*, unsigned, const GFxTextFormat*, const GFxTextParagraphFormat*);
};

// Forwards UTF-8 text and formatting with the middle flag set to one.

// The shared header omits these two nonvirtual text routines.
struct GFxStyledTextMethods : GFxStyledText {
    unsigned FUN_0098C950(const wchar_t*, unsigned, int, GFxTextFormat*, GFxTextParagraphFormat*);
    void FUN_0098D380(const wchar_t*, unsigned, GFxTextFormat*, GFxTextParagraphFormat*);
};

// Forwards wide text and formatting to the general text routine with mode 1.

// From src/ThirdParty_Scaleform/0x0098C630_FUN_0098C630.cpp
// FUNCTION: 0x0098C630
ScaleformUnknown* __fastcall FUN_0098C630(GFxStyledText* self, void*, const Iterator& it, const ScaleformUnknown* source) {
    if (!it.Valid())
        return ((ScaleformUnknown* (__thiscall *)(GFxStyledText*, const ScaleformUnknown*))FUN_0098C4A0)(self, source);

    unsigned index = it.index;
    unsigned offset = 0;
    if (index > 0) {
        ScaleformUnknown* prev = reinterpret_cast<List*>(&self->b)->unk0[--index].unk0;
        index = it.index;
        offset = prev->FUN_00985120();
        offset += prev->unk1C;
    }

    Owner temp = { FUN_00989E90(self)->FUN_0098B930(source) };
    List* paragraphs = reinterpret_cast<List*>(&self->b);
    List* savedList = paragraphs;
    paragraphs->FUN_0098C2F0(index, temp);
    ScaleformUnknown* remaining = static_cast<ScaleformUnknown* volatile&>(temp.unk0);
    if (remaining) {
        GArrayDataBase<Entry>* ranges = &remaining->unk10;
        ranges->FUN_00986B80(0);
        void* mem = ranges->unk0;
        if (mem) GMemory::Free(mem);
        GFxTextParagraphFormat* cb = remaining->unkC;
        if (cb) cb->Release();
        GMemory::Free(remaining);
        paragraphs = static_cast<List* volatile&>(savedList);
    }
    ScaleformUnknown* inserted = paragraphs->unk0[index].unk0;
    inserted->unk1C = offset;
    return inserted;
}

// From src/ThirdParty_Scaleform/0x0098D360_FUN_0098D360.cpp
// FUNCTION: 0x0098D360
unsigned GFxStyledTextForwarder::FUN_0098D360(const char* text, unsigned length, const GFxTextFormat* format, const GFxTextParagraphFormat* paragraphFormat)
{
    return FUN_0098C6F0(text, length, 1, format, paragraphFormat);
}

// From src/ThirdParty_Scaleform/0x0098D380_FUN_0098D380.cpp
// FUNCTION: 0x0098D380
void GFxStyledTextMethods::FUN_0098D380(const wchar_t* text, unsigned length,
    GFxTextFormat* format, GFxTextParagraphFormat* paragraphFormat)
{
    FUN_0098C950(text, length, 1, format, paragraphFormat);
}
