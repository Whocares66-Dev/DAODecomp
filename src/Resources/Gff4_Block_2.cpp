#include <wchar.h>
#include "Gff4/Block.h"
#include "Gff4/File.h"
#include "Gff4/Block.h"  // verified class header (tools/adopt.py)
#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)

namespace Gff4 {





}

namespace Gff4 {


unsigned int __cdecl ReadUint32(void* block, unsigned int offset);
}

namespace Gff4 {
class File;

}

namespace Gff4 {


void __cdecl CopyVector3(void* out, void* file, unsigned int offset);
}

namespace Gff4 {

}

class LocString {
public:
    char pad0[0x26];
    volatile bool hasText;
    void* GetText();
};

namespace Gff4 {




}

extern unsigned int DAT_00B0577C;

namespace Data {
float __cdecl ReadFloatAtOffset(void* buffer, unsigned int offset);
}

namespace Gff4 {

}

namespace Gff4 {


unsigned short __cdecl ReadUInt16(void* block, unsigned int offset);
}

// From src/Resources/0x00475930_Gff4_Block_SetStringPtr.cpp
// FUNCTION: 0x00475930
void Gff4::Block::SetStringPtr(unsigned int offset, wchar_t** str)
{
    wchar_t* data = *str;
    File* f = this->file;
    int len = wcslen(data) + 1;
    void* blk = f->NewBlockFwd(TypeWord(0xe), len, data);
    this->SetChild(offset, blk);
}

// From src/Resources/0x00479A90_Gff4_Block_ReadUint32Checked.cpp
// FUNCTION: 0x00479A90
unsigned int Gff4::Block::ReadUint32Checked(unsigned int offset, TypeWord typeWord)
{
    if (offset + 4 <= this->size) {
        return ReadUint32(this, offset);
    }
    return 0;
}

// From src/Resources/0x004D9450_Gff4_Block_Block.cpp
// FUNCTION: 0x004D9450
Gff4::Block::Block(File* file, unsigned int typeWord, void* data, unsigned int size, unsigned int count)
{
    this->file = file;
    this->typeWord = typeWord;
    this->data = data;
    this->size = size;
    this->buffer = (void*)count;
    this->children = 0;
}

// From src/Resources/0x005FEA20_Gff4_Block_ReadVector3Checked.cpp
// FUNCTION: 0x005FEA20
void* Gff4::Block::ReadVector3Checked(void* out, unsigned int offset, TypeWord typeWord)
{
    if (offset + 0x10 <= this->size) {
        CopyVector3(out, this, offset);
        return out;
    }
    float* f = (float*)out;
    f[0] = 0.0f;
    f[1] = 0.0f;
    f[2] = 0.0f;
    return out;
}

// From src/Resources/0x0062A060_Gff4_Block_GetBlockData.cpp
// FUNCTION: 0x0062A060
void* __cdecl Gff4::Block::GetBlockData(void* file, unsigned int offset)
{
    Gff4::Block* block = (Gff4::Block*)file;
    Gff4::Block* child = 0;
    if (block->FindChild(offset, &child)) {
        return (char*)child->data + 4;
    }
    return 0;
}

// From src/Resources/0x0062A180_Gff4_Block_GetBlockDataChecked.cpp
// FUNCTION: 0x0062A180
void* Gff4::Block::GetBlockDataChecked(unsigned int offset, TypeWord typeWord)
{
    if (offset + 4 <= this->size) {
        return GetBlockData(this, offset);
    }
    return 0;
}

// From src/Resources/0x006303C0_Gff4_Block_SetLocalisedString.cpp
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
        SetChild(fieldId + 4, blk);
        return;
    }
    RemoveChild(fieldId + 4);
    WriteUint32(fieldId + 4, &DAT_00B0577C);
}

// From src/Resources/0x00630AE0_Gff4_Block_ReadFloatAt.cpp
// FUNCTION: 0x00630AE0
float Gff4::Block::ReadFloatAt(unsigned int offset, TypeWord typeWord)
{
    if (offset + 4 <= this->size) {
        return Data::ReadFloatAtOffset(this, offset);
    }
    return 0.0f;
}

// From src/Resources/0x00697AA0_Gff4_Block_ReadQuaternionChecked.cpp
// FUNCTION: 0x00697AA0
void* Gff4::Block::ReadQuaternionChecked(void* out, unsigned int offset, TypeWord typeWord)
{
    if (offset + 0x10 <= this->size) {
        ReadQuaternion(out, this, offset);
        return out;
    }
    float* f = (float*)out;
    f[0] = 0.0f;
    f[1] = 0.0f;
    f[2] = 0.0f;
    f[3] = 1.0f;
    return out;
}

// From src/Resources/0x006EB700_Gff4_Block_ReadUInt16Checked.cpp
// FUNCTION: 0x006EB700
unsigned short Gff4::Block::ReadUInt16Checked(unsigned int offset, TypeWord typeWord)
{
    if (offset + 2 <= this->size) {
        return ReadUInt16(this, offset);
    }
    return 0;
}
