#include <wchar.h>
class LocString {
public:
    char pad0[0x26];
    volatile bool hasText;
    void* GetText();
};

namespace Gff4 {
struct TypeWord { unsigned int value; TypeWord(unsigned int v) : value(v) {} TypeWord(const TypeWord& o) : value(o.value) {} };
class File {
public:
    void* NewBlockFwd(TypeWord typeWord, unsigned int count, void* data);
};

class Block {
public:
    File* file;
    unsigned int typeWord;
    void* data;
    unsigned int size;
    void WriteUint32(unsigned int offset, unsigned int* value);
    void FUN_004DC530(unsigned int offset, void* p);
    void FUN_004DC680(unsigned int offset);
    void SetLocalisedString(unsigned int fieldId, void* localisedString);
};
}

extern unsigned int DAT_00B0577C;

// FUNCTION: 0x006303C0
void Gff4::Block::SetLocalisedString(unsigned int fieldId, void* localisedString)
{
    short* data;
    short* psVar3;
    short sVar1;
    void* pv = localisedString;
    localisedString = *(void**)((char*)pv + 4);
    WriteUint32(fieldId, (unsigned int*)&localisedString);
    bool flag = ((LocString*)pv)->hasText;
    if (flag) {
        pv = ((LocString*)pv)->GetText();
        if (*(unsigned int*)((char*)pv + 0x18) >= 8) {
            data = *(short**)((char*)pv + 4);
        } else {
            data = (short*)((char*)pv + 4);
        }
        Gff4::File* f = this->file;
        unsigned int count = wcslen((wchar_t*)data) + 1;
        void* blk = f->NewBlockFwd(Gff4::TypeWord(0xe), count, data);
        FUN_004DC530(fieldId + 4, blk);
        return;
    }
    FUN_004DC680(fieldId + 4);
    WriteUint32(fieldId + 4, &DAT_00B0577C);
}

