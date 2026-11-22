#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
// Isolate the reader header's legacy companion declarations.
#define TemplateView StructReaderTemplateView
#define wstring StructReaderWString
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef wstring
#undef TemplateView
#include <string>
#pragma inline_depth(0)

extern int DAT_00adef14;

class Stage {
public:
    void* data;
    unsigned size;

    void FindPlaceByTag(void* out, const wchar_t* tag);
    void* GetPlaceDefaultCamera(void* out, void* placeTag);
};

// FUNCTION: 0x007D1E10
void* Stage::GetPlaceDefaultCamera(void* out, void* placeTag)
{
    volatile int zero = 0;
    Gff4::StructReader local;
    int tmp[4];
    const wchar_t* tag;
    if (*(unsigned*)((char*)placeTag + 0x18) >= 8)
        tag = *(const wchar_t**)((char*)placeTag + 4);
    else
        tag = (const wchar_t*)((char*)placeTag + 4);
    FindPlaceByTag(&local, tag);
    if (local.dataPtr != 0) {
        placeTag = (void*)&DAT_00adef14;
        void* field = ((Gff4::TemplateView*)local.GetTemplateView(tmp))->FindFieldById(0x2afc);
        const wchar_t* s = (const wchar_t*)local.ReadStringPtr(field, &placeTag);
        ((std::wstring*)out)->std::basic_string<wchar_t>::basic_string(s);
        return out;
    }
    ((std::wstring*)out)->std::basic_string<wchar_t>::basic_string(L"");
    return out;
}
