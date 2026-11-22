// Isolate auxiliary declarations that differ between the verified headers.
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#define ECString ResourceECString
#define CClientExoApp ResourceClientExoApp
#include "Resources.h"
#undef CClientExoApp
#undef ECString
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#define wstring NativeWString
#include "ECBase/ECString.h"
#undef wstring
#include "Gff4/ImageView.h"
#define wstring RimWString
#define ECString RimECString
#define vector RimVector
#define StructReader RimStructReader
#define TemplateView RimTemplateView
#include "RIMTreeManager.h"
#undef TemplateView
#undef StructReader
#undef vector
#undef ECString
#undef wstring
#define wstring ReaderWString
#define ImageView ReaderImageView
#include "Gff4/StructReader.h"
#undef ImageView
#undef wstring

class ModuleResourceManager : public RIMTreeManager {
public:
    ECBase::ECString loadedModuleName;
};
extern const wchar_t DAT_00ade368[];
struct SmallImage { unsigned char* data; unsigned size; SmallImage(void* d, unsigned s) : data((unsigned char*)d), size(s) {} };

// ReadWStringById constructs a string in caller-provided storage.
struct ReadStringResult {
    wchar_t storage[14];
    __forceinline ReadStringResult(Gff4::StructReader& reader, unsigned id, const std::wstring& defaultText) {
        reader.ReadWStringById(this, id, (void*)&defaultText);
    }
    __forceinline ~ReadStringResult() { ((std::wstring*)this)->~wstring(); }
};

class CCModule {
public:
    char pad0[0x30c];
    Gff4::StructReader structReader;
    char pad1[0x470 - 0x30c - 0x10];
    ECBase::ECDynArray<Resources> cifs;
    void ReadRimTreesFromCifs(void* reader);
};

// FUNCTION: 0x005FF100
void CCModule::ReadRimTreesFromCifs(void* reader)
{
    bool notSame = true;
    ModuleResourceManager* mrm = *(ModuleResourceManager**)((char*)g_clientExoApp + 0xc0);
    void* root = mrm->rootTree;
    if (root != 0) {
        ReadStringResult text(structReader, 0xcdd, std::wstring());
        if (((ECBase::ECString*)&text)->EqualsNoCase(&mrm->loadedModuleName) == notSame)
            notSame = false;
    }
    if (notSame)
        mrm->ReadTree((Gff4::RimStructReader*)reader, 0);
    for (unsigned int i = 0; i < cifs.size(); ++i) {
        SmallImage v(cifs[i].Data(), cifs[i].Size());
        if (v.data != 0 && v.size > 0x1c && *(unsigned int*)v.data == 0x20464647 &&
            ((unsigned int*)v.data)[1] == 0x302e3456) {
            Gff4::StructReader buf;
            ((Gff4::ImageView*)&v)->GetRootStructReader(&buf);
            std::wstring name = cifs[i].GetSourceName();
            typedef std::wstring (__thiscall std::NativeWString::*Substring)(unsigned, unsigned) const;
            Substring substring = reinterpret_cast<Substring>(static_cast<std::NativeWString (std::NativeWString::*)(unsigned, unsigned) const>(&std::NativeWString::substr));
            name = (((std::NativeWString*)&name)->*substring)(0, ((ECBase::ECString*)&name)->Find(DAT_00ade368, 0));
            mrm->ReadTree((Gff4::RimStructReader*)&buf, (const std::RimWString*)&name);
        }
    }
}
