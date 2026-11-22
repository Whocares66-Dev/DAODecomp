// The headers still contain private, incompatible dependency sketches. Keep
// those sketches distinct from the verified declarations used below.
#define _interlockedbittestandset intrin_bittestandset
#define _interlockedbittestandreset intrin_bittestandreset
#include <intrin.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include <windows.h>
#include "CRules.h"
#define wstring ECStringWString
#include "ECBase/ECString.h"
#undef wstring
#define wstring StructReaderWString
#define ImageView StructReaderImageView
#define ListReader StructReaderListReader
#include "Gff4/StructReader.h"
#undef ListReader
#undef ImageView
#undef wstring
#define StructReader ListStructReader
#define ImageView ListImageView
#include "Gff4/ListReader.h"
#undef ImageView
#undef StructReader
#define ECString ResourceECString
#include "Resources.h"
#undef ECString
#include "Gff4/ImageView.h"

__forceinline const wchar_t* StringChars(const std::wstring& text) {
    const wchar_t* p = *(const wchar_t* const*)text.buffer;
    if (text.capacity < 8) p = text.buffer;
    return p;
}

__forceinline bool GetString(C2DASource* table, unsigned short row, std::wstring* name) { return table->GetStringByRowId(row, 0xfd8403d5, name); }

extern unsigned int DAT_00AF046C;
extern CRules* g_rules;
class CResGFF { public: unsigned int ReadFieldDWORD(void*, const char*, int*, unsigned int); };
template<class T> class FixedArray {
public:
    T* data; unsigned int count;
    void Resize(unsigned int);
    T& operator[](unsigned int i);
};
extern unsigned int DAT_00C36E90;
template<class T> __forceinline T& FixedArray<T>::operator[](unsigned int i) {
    if (i >= count) return (T&)DAT_00C36E90; return data[i];
}
namespace Pathfinding {
class AreaGridEntry { public:
    int unk0, unk4, unk8;
    AreaGridEntry(Gff4::StructReader, bool, const wchar_t*);
};
}
class CCPlaceable {
public:
    char pad0[0x4F0]; unsigned short appearance;
    char pad1[0x690-0x4F2]; FixedArray<unsigned int> walkPatches;
    char pad2[0x6B8-0x698]; Resources resources;
    bool LoadWalkPatches(CResGFF*, void*);
};
// FUNCTION: 0x007500E0
bool CCPlaceable::LoadWalkPatches(CResGFF* gff, void* ref)
{
    int success = 0;
    unsigned int appearanceId = gff->ReadFieldDWORD(ref, "Appearance", &success, 0);
    std::wstring name;
    C2DASource* table = g_rules->gdaStore->FindTable(0x5d);
    if (GetString(table, appearance, &name)) {
        std::wstring filename;
        ECBase::ECString::Format(&filename, (unsigned short*)L"%ls_%ld.pwk", StringChars(name), appearanceId);
        resources = Resources::Find(&filename, DAT_00AF046C);
        if (resources.resource) {
            unsigned int sz = resources.Size();
            unsigned int viewStorage[2];
            Gff4::ImageView& view = *(Gff4::ImageView*)viewStorage;
            view.unk0 = (unsigned int)resources.Data();
            view.unk4 = sz;
            if (view.unk0 && sz > 0x1c && ((unsigned int*)view.unk0)[0] == 0x20464647 && ((unsigned int*)view.unk0)[1] == 0x302e3456) {
                Gff4::StructReader sr;
                view.GetRootStructReader(&sr);
                Gff4::ListReader lr;
                sr.ReadListById(&lr, 0xbc8);
                unsigned int n = lr.first ? *lr.first : 0;
                walkPatches.Resize(n);
                for (unsigned int i = 0; i < n; ++i) {
                    Gff4::ListStructReader raw = lr.GetStructElement(i);
                    Gff4::StructReader& el = (Gff4::StructReader&)raw;
                    walkPatches[i] = (unsigned int)new Pathfinding::AreaGridEntry(el, false, StringChars(filename));
                }
            }
        }
    }
    return false;
}
