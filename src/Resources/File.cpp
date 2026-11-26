#include "Gff4/File.h"
#include "Gff4/TypeWord.h" // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h" // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h"
#include "Gff4/File.h" // verified class header (tools/adopt.py)
#include "Gff4/Template.h"
#include <string.h>
#include "Gff4/Block.h"
#include "Gff4/Field.h" // verified class header (tools/adopt.py)
#include <algorithm>
#include "Gff4/Template.h" // verified class header (tools/adopt.py)
#include "Map.h"

class Stub
{
public:
    int SetDword_0x8(int);
};

namespace Gff4
{

}

namespace Gff4
{
unsigned int __cdecl GetPrimitiveAlignment(unsigned int type);
}

namespace Gff4
{
unsigned int __cdecl GetPrimitiveSize(unsigned int type);
}

namespace Gff4
{
bool __stdcall GetTypeLayout(void* file, TypeWord typeWord, unsigned int count, unsigned int offset,
    unsigned int* outSize, unsigned int* outPadded, unsigned int* outAlign);
}

template <> void std::vector<Gff4::Template>::push_back(const Gff4::Template& value);

// From src/Resources/0x004D96A0_Gff4_File_GetStructAlignment.cpp

// FUNCTION: 0x004D96A0
unsigned int Gff4::File::GetStructAlignment(void* view)
{
    Gff4::TemplateView* v = (Gff4::TemplateView*)view;
    unsigned int count = (unsigned int)v->GetFieldCount();
    if (count != 0) {
        unsigned int index = 0;
        while (index < count) {
            int* field = (int*)v->GetFieldByIndex((int)index);
            if (field[2] == 0) {
                return GetTypeAlignment(Gff4::TypeWord((unsigned int)field[1]));
            }
            index = index + 1;
        }
    }
    return 1;
}

// From src/Resources/0x004DA5C0_Gff4_File_GetTypeAlignment.cpp
// FUNCTION: 0x004DA5C0
unsigned int Gff4::File::GetTypeAlignment(TypeWord typeWord)
{
    TemplateView buf;
    unsigned char c31 = (unsigned char)(typeWord.value >> 31);
    if ((c31 & 1) == 0) {
        unsigned char c29 = (unsigned char)(typeWord.value >> 29);
        if ((c29 & 1) == 0) {
            unsigned char c30 = (unsigned char)(typeWord.value >> 30);
            if ((c30 & 1) != 0) {
                void* view = GetTemplateView(&buf, typeWord.value & 0xffff);
                return GetStructAlignment(view);
            }
            return GetPrimitiveAlignment(typeWord.value & 0xffff);
        }
    }
    return 4;
}

// From src/Resources/0x004DA630_Gff4_File_GetTypeSize.cpp
// FUNCTION: 0x004DA630
unsigned int Gff4::File::GetTypeSize(TypeWord typeWord)
{
    TemplateView buf;
    unsigned char c31 = (unsigned char)(typeWord.value >> 31);
    if ((c31 & 1) != 0) {
        return 4;
    }
    unsigned char c29 = (unsigned char)(typeWord.value >> 29);
    if ((c29 & 1) != 0) {
        bool r = (typeWord.value & 0xffff) == 0xffff;
        unsigned int s = r ? 8 : 4;
        return s;
    }
    unsigned short idx = (unsigned short)typeWord.value;
    unsigned char c30 = (unsigned char)(typeWord.value >> 30);
    if ((c30 & 1) != 0) {
        return GetTemplateView(&buf, idx)->GetStructSize();
    }
    return GetPrimitiveSize(idx);
}

// From src/Resources/0x004DAAF0_Gff4_File_GetTypeAlignmentFwd.cpp
// FUNCTION: 0x004DAAF0
unsigned int Gff4::File::GetTypeAlignmentFwd(TypeWord typeWord)
{
    return GetTypeAlignment(typeWord);
}

// From src/Resources/0x004DAB10_Gff4_File_GetTypeSizeFwd.cpp
// FUNCTION: 0x004DAB10
unsigned int Gff4::File::GetTypeSizeFwd(TypeWord typeWord)
{
    return GetTypeSize(typeWord);
}

// From src/Resources/0x004DAB30_Gff4_File_FieldLess.cpp
// FUNCTION: 0x004DAB30
bool Gff4::File::FieldLess(void* a, void* b)
{
    unsigned int alignA = GetTypeAlignment(*(TypeWord*)&((unsigned int*)a)[1]);
    unsigned int alignB = GetTypeAlignment(*(TypeWord*)&((unsigned int*)b)[1]);
    if (alignB < alignA) {
        return true;
    }
    if (alignA < alignB) {
        return false;
    }
    bool less = *(unsigned int*)a < *(unsigned int*)b;
    return less;
}

// From src/Resources/0x004DB0B0_Gff4_File_GetTypeLayoutFwd.cpp
// FUNCTION: 0x004DB0B0
bool Gff4::File::GetTypeLayoutFwd(TypeWord typeWord, unsigned int count, unsigned int offset, unsigned int* outSize,
    unsigned int* outPadded, unsigned int* outAlign)
{
    return GetTypeLayout(this, typeWord, count, offset, outSize, outPadded, outAlign);
}

// From src/Resources/0x004DB0E0_Gff4_File_NewBlockFwd.cpp
// FUNCTION: 0x004DB0E0
Gff4::Block* Gff4::File::NewBlockFwd(TypeWord typeWord, unsigned int count, void* data)
{
    return NewBlock(this, typeWord, count, data);
}

// From src/Resources/0x004DEE40_Gff4_File_File.cpp
// FUNCTION: 0x004DEE40
Gff4::File::File()
    : head()
    , templates(0)
{
    head.magic = 0x20464647;
    head.version = 0x302e3456;
    head.platform = 0x20204350;
    Gff4::Template value;
    value.unkC = -1;
    templates.push_back(value);
}

// From src/Resources/0x004DEF00_Gff4_File_Reset.cpp
// FUNCTION: 0x004DEF00
void Gff4::File::Reset()
{
    head.unk14 = 0;
    head.unk18 = 0;
    templates.Clear(false);
}

// From src/Resources/0x004DF230_Gff4_File_AddTemplate.cpp
// FUNCTION: 0x004DF230
int Gff4::File::AddTemplate(void* templateByValue)
{
    // the built template is the call's temporary: its address is the returned pointer
    return AddBuiltTemplate(&static_cast<const Template&>(BuildTemplate(*(const Template*)templateByValue)));
}

// From src/Resources/0x007025B0_Gff4_File_NewInt32Value.cpp
// FUNCTION: 0x007025B0
void* Gff4::File::NewInt32Value(const int* value)
{
    Block* block = NewBlockFwd(TypeWord(5), 0, 0);
    block->WriteUint32(0, (unsigned int*)value);
    return block;
}

// From src/Resources/0x007025E0_Gff4_File_NewFloatValue.cpp
// FUNCTION: 0x007025E0
void* Gff4::File::NewFloatValue(const float* value)
{
    Gff4::Field* f = (Gff4::Field*)NewBlockFwd(Gff4::TypeWord(8), 0, 0);
    f->StoreFloat(0, (float*)value);
    return f;
}

// From src/Resources/0x007028A0_Gff4_File_NewUInt32Value.cpp
// FUNCTION: 0x007028A0
void* Gff4::File::NewUInt32Value(const unsigned int* value)
{
    Block* block = NewBlockFwd(TypeWord(4), 0, 0);
    block->WriteUint32(0, value);
    return block;
}

// From src/Resources/0x00A2B720_Gff4_File_MakeSortedStruct.cpp
// FUNCTION: 0x00A2B720
Gff4::Template Gff4::File::MakeSortedStruct(Template def)
{
    std::sort(def.fields.begin(), def.fields.end(), (bool (*)(const Field&, const Field&))Field::LabelLess);
    if (!def.unkC)
        def.unkC = 1;
    return def;
}

// From src/Resources/0x004DAF10_Gff4_File_AssignBlockOffsets.cpp
extern unsigned int DAT_00AF0F9C;

// FUNCTION: 0x004DAF10
bool Gff4::File::AssignBlockOffsets(Block* block, unsigned int* outStart, unsigned int* outEnd)
{
    {
        unsigned int base = *outEnd;
        unsigned int typeWord = block->typeWord;
        unsigned int count = 0;
        if (typeWord == 14 || (static_cast<unsigned char>(typeWord >> 31) & 1)) {
            count = block->ReadUint32Checked(0, TypeWord(4));
        }

        unsigned int size = 0;
        unsigned int padding = 0;
        unsigned int alignment;
        GetTypeLayout(this, TypeWord(typeWord), count, base, &size, &padding, &alignment);
        *outStart = base + padding;
        *outEnd = *outStart + size;
    }

    Map<unsigned int, Block*>* children = reinterpret_cast<Map<unsigned int, Block*>*>(block->children);
    if (children) {
        Map<unsigned int, Block*>::Iterator cursor = children->Begin();
        while (cursor.valid) {
            unsigned int field = children->Key(cursor);
            Block* child = children->Value(cursor);

            if (child) {
                unsigned int childOffset = 0;
                if (!AssignBlockOffsets(child, &childOffset, outEnd)) {
                    return false;
                }
                block->WriteUint32(field, &childOffset);
            } else {
                block->WriteUint32(field, &DAT_00AF0F9C);
            }

            if (!cursor.valid) {
                break;
            }
            ++cursor.it;
            if (cursor.it == children->entries.end()) {
                break;
            }
        }
    }
    return true;
}

// From src/Resources/0x004D9830_Gff4_File_SetPlatform.cpp
// FUNCTION: 0x004D9830
int Gff4::File::SetPlatform(int a0)
{
    return ((Stub*)this)->SetDword_0x8(a0);
}
