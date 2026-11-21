// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Best score 4, zero byte differences; reference at +0x114 resolves to ECString constructor rather than library Assign. Inline constructor with Assign changes exception state and code layout (score 294); direct temporary Assign scores 19 at +0x113, with exception-state store before rather than after Assign. Cursor expression and size temporary align all other instructions. Suspect constructor folded with Assign; conversion and object layout need investigation.
#include <windows.h>
namespace std { class wstring { public: wstring() {} wstring(const wstring&); ~wstring(); char data[0x1c]; }; }
namespace ECBase { class ECString : public std::wstring { public: ECString(const char* s, unsigned n) { Assign(s,n); } wchar_t* Assign(const char*, unsigned); operator const wchar_t*() { return (const wchar_t*)this; } }; }
class LocString { public:
 LocString();
 LocString(const LocString& other) : resolved(other.resolved), stringId(other.stringId), text(other.text), tlkFlag(other.tlkFlag), hasText(other.hasText), isLiteral(other.isLiteral) {}
 void SetText(const wchar_t*);
 char resolved; int stringId; std::wstring text; char tlkFlag, hasText, isLiteral;
};
class CResGFF { public:
 unsigned FindFieldIndex(unsigned*, char*); void* GetStructField(unsigned*, unsigned); void* GetFieldDataPtr(void*, int*);
 LocString ReadFieldCExoLocString(unsigned*, char*, int*, const LocString&);
};
// FUNCTION: 0x00A37300
LocString CResGFF::ReadFieldCExoLocString(unsigned* structRef, char* label, int* success, const LocString& defaultValue)
{
 LocString local;
 if (!structRef || !label) { *success = 0; return defaultValue; }
 unsigned index = FindFieldIndex(structRef, label);
 int* field = (int*)GetStructField(structRef,index);
 if (!field || *field != 12) { *success = 0; return defaultValue; }
 field = (int*)GetFieldDataPtr(field,(int*)&label);
 if (!field || (unsigned)label < 4) { *success = 0; return defaultValue; }
 unsigned size = (unsigned)*field + 4; if ((unsigned)label < size) { *success = 0; return defaultValue; }
 char* p = (char*)field; p += 4; local.stringId = *(int*)p; p += 4; unsigned count = *(unsigned*)p; p += 4; if (count > 0) { p += 4; unsigned n = *(unsigned*)p; local.SetText(ECBase::ECString(p + 4,n)); }
 *success = 1;
 return local;
}



