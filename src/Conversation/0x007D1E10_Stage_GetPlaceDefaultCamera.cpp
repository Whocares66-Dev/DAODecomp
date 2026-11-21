#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
};
}

extern int DAT_00adef14;

namespace Gff4 {

struct StructReader {
    int unk0;
    int unk4;
    int unk8;
    void* dataPtr;
    void* GetTemplateView(void* out);
    void* ReadStringPtr(void* field, void* defaultValue);
};
}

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
        ((std::wstring*)out)->std::wstring::wstring(s);
        return out;
    }
    ((std::wstring*)out)->std::wstring::wstring(L"");
    return out;
}
