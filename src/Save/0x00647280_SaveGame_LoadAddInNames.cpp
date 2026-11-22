#define _interlockedbittestandset _intrin_bittestandset
#define _interlockedbittestandreset _intrin_bittestandreset
#include <intrin.h>
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
#include "ECBase/ECString.h"
#include "Gff4/ImageView.h"
#include "Gff4/TemplateView.h"

// Each reader header also declares private dependency layouts.
#define ImageView StructReaderImageLayout
#define TemplateView StructReaderTemplateLayout
#define ListReader StructReaderListLayout
#define wstring StructReaderStringLayout
#include "Gff4/StructReader.h"
#undef wstring
#undef ListReader
#undef TemplateView
#undef ImageView

#define StructReader ListElementLayout
#define ImageView ListReaderImageLayout
#include "Gff4/ListReader.h"
#undef ImageView
#undef StructReader

typedef Gff4::StructReader (Gff4::ListReader::*ReadStruct)(unsigned);

static __forceinline unsigned char FieldFlags(const Gff4::Field* field)
{
    return static_cast<unsigned char>(field->typeWord >> 30);
}

static __forceinline void InitImage(Gff4::ImageView& image, unsigned char* buffer, unsigned length)
{
    image.unk0 = reinterpret_cast<unsigned>(buffer);
    image.unk4 = length;
}

// Candidate for 0x00647280 SaveGame::LoadAddInNames.

// The save loader uses the out-of-line string destructor and assignment.
struct SaveText_FUN_004C0DB0 {
    wchar_t storage[sizeof(std::wstring) / sizeof(wchar_t)];
    ~SaveText_FUN_004C0DB0();
    std::wstring& FUN_004C2AB0(const SaveText_FUN_004C0DB0& value);
    unsigned size() const { return reinterpret_cast<const std::wstring*>(storage)->size(); }
};

// Each constructor is a distinct, out-of-line entry point in the game.
struct DefaultText_FUN_004C0D90 : SaveText_FUN_004C0DB0 {
    DefaultText_FUN_004C0D90();
};
struct CopiedText_FUN_004C2510 : SaveText_FUN_004C0DB0 {
    explicit CopiedText_FUN_004C2510(const std::wstring&);
};

// These functions construct a string in the caller's hidden return slot.
typedef SaveText_FUN_004C0DB0 (Gff4::StructReader::*ReadText)(unsigned, const SaveText_FUN_004C0DB0&);
typedef SaveText_FUN_004C0DB0 (Gff4::ListReader::*ReadElement)(unsigned);

class String {
public:
    SaveText_FUN_004C0DB0 ToLowerAscii();
};

class AddInInfo {
public:
    std::wstring name;
    std::wstring text;
    int pad[2];
    int flag;
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* At(unsigned int index);
};
}

template<> void std::vector<AddInInfo>::resize(size_type n);

class ClientOptionsData {
public:
    char pad[0x118];
    void* GetAddress_0xC();
};
class CClientOptions {
public:
    char pad[0x118];
};
extern CClientOptions* g_ClientOptions;

class Stub {
public:
    std::wstring* GetAddress_0xC();
};

class SaveGame {
public:
    __int64 beginSaveClock;
    unsigned char* fileBuffer;
    unsigned int fileSize;
    bool LoadAddInNames(std::vector<AddInInfo>* addIns);
};

// FUNCTION: 0x00647280
bool SaveGame::LoadAddInNames(std::vector<AddInInfo>* addIns)
{
    ECBase::ECDynArray<AddInInfo>* entries = reinterpret_cast<ECBase::ECDynArray<AddInInfo>*>(addIns);
    const ReadStruct getStruct = reinterpret_cast<ReadStruct>(&Gff4::ListReader::GetStructElement);
    const ReadText readText = reinterpret_cast<ReadText>(&Gff4::StructReader::ReadWStringById);
    const ReadElement readElement = reinterpret_cast<ReadElement>(&Gff4::ListReader::GetElement);
    union {
        struct { unsigned int count, offset; Gff4::ImageView image; };
        struct {
            Gff4::ListReader oldList;
            union { Gff4::TemplateView tmpView; Gff4::ListReader list; };
            Gff4::StructReader root;
        } readers;
    };
    InitImage(image, fileBuffer, fileSize);
    CopiedText_FUN_004C2510 lang0(*((Stub*)((char*)g_ClientOptions + 0x118))->GetAddress_0xC());
    lang0.FUN_004C2AB0(((String*)&lang0)->ToLowerAscii());
    ECBase::ECString& lang = (ECBase::ECString&)lang0;
    unsigned int id;
    if (lang == L"fr-fr") id = 0x4026;
    else if (lang == L"it-it") id = 0x4027;
    else if (lang == L"de-de") id = 0x4028;
    else if (lang == L"es-es") id = 0x4029;
    else if (lang == L"pl-pl") id = 0x402a;
    else if (lang == L"ru-ru") id = 0x402b;
    else if (lang == L"pseudo") id = 0x402c;
    else if (lang == L"cs-cz") id = 0x402d;
    else id = (lang == L"hu-hu" ? 9 : 0) + 0x4025;

    if (image.unk0 != 0 && image.unk4 > 0x1c
        && ((unsigned int*)image.unk0)[0] == 0x20464647
        && ((unsigned int*)image.unk0)[1] == 0x302e3456) {
        image.GetRootStructReader(&readers.root);
        if (readers.root.dataPtr != 0) {
            Gff4::Field* f = (Gff4::Field*) reinterpret_cast<Gff4::TemplateView*>(readers.root.GetTemplateView(&readers.tmpView))->FindFieldById(0x3e86);
            if ((FieldFlags(f) & 1) != 0) {
                readers.root.ReadListById(&readers.list, 0x3e86);
                if (readers.list.unk0 != 0) {
                    count = *(unsigned int*)readers.list.unk0;
                    addIns->resize(count);
                    for (unsigned int i = 0; i < count; i++) {
                        reinterpret_cast<SaveText_FUN_004C0DB0&>(entries->At(i)->name).FUN_004C2AB0(
                            ((readers.list.*getStruct)(i).*readText)(0x4024, DefaultText_FUN_004C0D90()));
                        reinterpret_cast<SaveText_FUN_004C0DB0&>(entries->At(i)->text).FUN_004C2AB0(
                            ((readers.list.*getStruct)(i).*readText)(id, DefaultText_FUN_004C0D90()));
                        if (entries->At(i)->text.size() == 0)
                            reinterpret_cast<SaveText_FUN_004C0DB0&>(entries->At(i)->text).FUN_004C2AB0(
                                reinterpret_cast<const SaveText_FUN_004C0DB0&>(entries->At(i)->name));
                    }
                    return true;
                }
            } else {
                readers.root.GetListReaderById(&readers.oldList, 0x3e86);
                if (readers.oldList.unk0 != 0 && readers.oldList.unk4 != 0xffffffff) {
                    unsigned int count = *(unsigned int*)(readers.oldList.unk4 + readers.oldList.unk0);
                    addIns->resize(count);
                    for (unsigned int i = 0; i < count; i++) {
                        reinterpret_cast<SaveText_FUN_004C0DB0&>(entries->At(i)->text).FUN_004C2AB0(
                            (readers.oldList.*readElement)(i));
                        reinterpret_cast<SaveText_FUN_004C0DB0&>(entries->At(i)->name).FUN_004C2AB0(
                            (readers.oldList.*readElement)(i));
                    }
                    return true;
                }
            }
        }
    }
    return false;
}
