// Isolate companion declarations bundled with the verified headers.
#define wstring VerifiedWString
#include "ECBase/ECString.h"
#undef wstring
#define _interlockedbittestandset reader_bittestandset
#define _interlockedbittestandreset reader_bittestandreset
#define wstring ReaderWString
#define TemplateView StructReaderTemplateView
#include "Gff4/StructReader.h"
#undef TemplateView
#undef wstring
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
#include "Gff4/TemplateView.h"
#define C2DASource CRulesC2DASource
#include "CRules.h"
#undef C2DASource
#include "C2DASource.h"

// Retain the original out-of-line string operations with the verified layout.
namespace std {
class wstring : public VerifiedWString {
public:
    wstring();
    wstring(const wchar_t*);
    ~wstring();
    wstring& operator=(const wstring&);
};
}

class StringBuffer : public std::wstring {
public:
    wchar_t gsBuffer[0];
};

class String {
public:
    std::wstring ToLowerAscii();
};

class LocString {
public:
    LocString();
    LocString(unsigned int stringId);
    LocString& operator=(const LocString& other);
    __forceinline LocString* CopyTo(LocString* d) const {
        d->resolved = resolved;
        d->stringId = stringId;
        d->text = text;
        d->tlkFlag = tlkFlag;
        d->hasText = hasText;
        d->isLiteral = isLiteral;
        return d;
    }
    unsigned char resolved;
    char pad0[3];
    unsigned int stringId;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
};

extern CRules* g_rules;

class HeroInfo {
public:
    void ReadMetaBackground(Gff4::StructReader reader, LocString* dest);
};

// FUNCTION: 0x006CC6A0
void HeroInfo::ReadMetaBackground(Gff4::StructReader reader, LocString* dest)
{
    LocString* out = LocString().CopyTo(dest);
    char buffer[4];
    *(unsigned int*)buffer = 0;
    void* field;
    {
        Gff4::TemplateView view;
        field = ((Gff4::TemplateView*)reader.GetTemplateView(&view))->FindFieldById(0x41a5);
    }
    int id1 = reader.ReadDword((unsigned int*)field, (unsigned int*)buffer);
    *(unsigned int*)buffer = 0;
    {
        Gff4::TemplateView view;
        field = ((Gff4::TemplateView*)reader.GetTemplateView(&view))->FindFieldById(0x41a6);
    }
    int rowId = reader.ReadDword((unsigned int*)field, (unsigned int*)buffer);
    C2DASource* t1 = (C2DASource*)g_rules->gdaStore->FindTable(5);
    C2DASource* t2 = (C2DASource*)g_rules->gdaStore->FindTable(0xd2);
    if (t1 != 0 && t2 != 0) {
        StringBuffer key;
        if (t1->GetStringByRowId(id1, 0xb49ca166, &key)) {
            int value;
            bool ok = (unsigned char)t2->GetIntByRowId(rowId, ((ECBase::ECString*)&((String*)&key)->ToLowerAscii())->Crc32(), &value) != 0;
            if (ok) {
                *out = LocString(value);
            }
        }
    }
}



