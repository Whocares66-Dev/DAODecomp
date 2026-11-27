#include "CBWCBlowFish/Block.h"
#include "Gff4/Block.h"
#include "Map.h"
#include "Gff4/File.h"
#include "LocString.h"
#include <string>
#include <new>
#include <wchar.h>

namespace Data { namespace StructAccessor { void* ReadFieldNameSet(void*, void*, unsigned int); } }

extern const unsigned int DAT_00AF0F9C;

namespace Gff4 { void* __cdecl ReadChildString(void*, void*, unsigned int); }
namespace Gff4 { void* __cdecl CopyFloatVector4At(void*, void*, int); }

// FUNCTION: 0x00474E10
void Gff4::Block::WriteUint32(unsigned int offset, const unsigned int* value)
{
    *(unsigned int*)((unsigned char*)this->data + offset) = *value;
}

// FUNCTION: 0x00478A40
void Gff4::Block::SetString(unsigned int field, std::wstring* text)
{
    const wchar_t* data = text->c_str();
    Gff4::File* file = this->file;
    unsigned int count = wcslen(data) + 1;
    Block* block = file->NewBlockFwd(Gff4::TypeWord(0xe), count, (void*)data);
    this->SetChild(field, block);
}

// FUNCTION: 0x00479AB0
unsigned char Gff4::Block::ReadByteChecked(unsigned int offset, TypeWord typeWord)
{
    if (offset + 1 <= this->size) {
        return ReadByte(this, offset);
    }
    return 0;
}

// FUNCTION: 0x004D9DB0
bool Gff4::Block::FindChild(unsigned int offset, Block** child)
{
    Block* result = 0;
    if (children) {
        Map<unsigned int, Block*>::Iterator i = static_cast<Map<unsigned int, Block*>*>(children)->TryFind(offset);
        if (i.valid) result = i.it->second;
    }
    *child = result;
    return result != 0;
}

// FUNCTION: 0x004DACD0
bool Gff4::Block::IsUnset(unsigned int offset, TypeWord typeWord)
{
    unsigned int length = file->GetTypeSizeFwd(typeWord);
    if (data) {
        unsigned char* p = (unsigned char*)data + offset;
        for (unsigned int i = 0; i < length; ++i, ++p) {
            if (*p != 0xff) return false;
        }
    }
    typedef Map<unsigned int, Block*> Children;
    Children* owner = static_cast<Children*>(children);
    if (owner) {
        Children::Iterator i = owner->Begin();
        for (; i.valid; static_cast<Children*>(children)->Next(i)) {
            unsigned int key = static_cast<Children*>(children)->Key(i);
            if (key >= offset && key < offset + length) return false;
        }
    }
    return true;
}

// FUNCTION: 0x004DC430
void Gff4::Block::Clear() {
 typedef Map<unsigned int, Block*> Children;
 if (children) {
  Children::Iterator i = static_cast<Children*>(children)->Begin();
  if (i.valid) {
   for (;;) {
    bool cur = i.valid;
    Block* child = static_cast<Children*>(children)->Value(i);
    if (child) { child->Clear(); delete child; }
    Children::Tree* t = &static_cast<Children*>(children)->entries;
    if (!cur) break;
    i.it._Inc();
    if (i.it == t->end() || !i.valid) break;
   }
  }
  delete static_cast<Children*>(children);
  children = 0;
 }
 ::operator delete(buffer); buffer = 0; data = 0;
}

// From src/Resources/0x004DC680_Gff4_Block_RemoveChild.cpp
// FUNCTION: 0x004DC680
bool Gff4::Block::RemoveChild(unsigned int offset)
{
    typedef Map<unsigned int, Block*> ChildMap;
    if (this->children != 0) {
        ChildMap::Tree::iterator it;
        bool found = false;
        {
            ChildMap::Iterator result = static_cast<ChildMap*>(this->children)->TryFind(offset);
            if (result.valid) {
                it = result.it;
                found = true;
            }
        }
        if (found) {
            Block* child = it->second;
            if (child != 0) {
                child->Clear();
                delete child;
            }
            static_cast<ChildMap*>(this->children)->entries.erase(it);
        }
        if (static_cast<ChildMap*>(this->children)->entries.size() == 0) {
            delete static_cast<ChildMap*>(this->children);
            this->children = 0;
        }
    }
    WriteUint32(offset, &DAT_00AF0F9C);
    return true;
}

// From src/Resources/0x004EF090_CBWCBlowFish_Block_Block.cpp

// FUNCTION: 0x004EF090
CBWCBlowFish::Block::Block(unsigned int a, unsigned int b)
{
    this->a = a;
    this->b = b;
}


// FUNCTION: 0x005FE3E0
void Gff4::Block::WriteVector4AlignedAt(unsigned int offset, __m128* source)
{
    *(__m128*)((unsigned char*)this->data + offset) = *source;
}

// FUNCTION: 0x0062A040
void Gff4::Block::WriteByte(unsigned int offset, unsigned char* value)
{
    ((unsigned char*)data)[offset] = *value;
}

// FUNCTION: 0x0062A1A0
unsigned char Gff4::Block::ReadByte(void* file, unsigned int offset)
{
    Gff4::Block* block = (Gff4::Block*)file;
    return ((unsigned char*)block->data)[offset];
}

// FUNCTION: 0x0062F700
void* Gff4::Block::ReadTlkStringAt(void* out, unsigned int offset, TypeWord typeWord)
{
    volatile unsigned int local = 0;
    if (offset + 8 <= this->size) {
        Data::StructAccessor::ReadFieldNameSet(out, this, offset);
        return out;
    }
    ((LocString*)out)->LocString::LocString();
    return out;
}

// FUNCTION: 0x00642DF0
void Gff4::Block::WriteUInt64(unsigned int offset, unsigned long long* value)
{
    *(unsigned long long*)((unsigned char*)this->data + offset) = *value;
}

// FUNCTION: 0x00643400
unsigned long long Gff4::Block::ReadUInt64(void* file, int offset)
{
    Gff4::Block* block = (Gff4::Block*)file;
    return *(unsigned long long*)((unsigned char*)block->data + offset);
}

// FUNCTION: 0x00643980
unsigned long long Gff4::Block::ReadUInt64Checked(unsigned int offset, TypeWord typeWord)
{
    if (offset + 8 <= this->size) {
        return Gff4::Block::ReadUInt64(this, offset);
    }
    return 0;
}

// FUNCTION: 0x00695470
void Gff4::Block::WriteVector4At(unsigned int offset, float* q)
{
    float* p = (float*)((unsigned char*)this->data + offset);
    p[0] = q[0];
    p[1] = q[1];
    p[2] = q[2];
    p[3] = q[3];
}

// FUNCTION: 0x006954A0
float* __cdecl Gff4::Block::ReadFloatVector4At(float* out, void* structPtr, unsigned int offset)
{
    Gff4::CopyFloatVector4At(out, ((Gff4::Block*)structPtr)->data, offset);
    return out;
}

// FUNCTION: 0x006969D0
void* __cdecl Gff4::Block::ReadQuaternion(void* out, void* file, int offset)
{
    ReadFloatVector4At((float*)out, file, offset);
    return out;
}

// FUNCTION: 0x006A4D50
unsigned short Gff4::Block::ReadUInt16(void* file, int offset)
{
    Gff4::Block* block = (Gff4::Block*)file;
    return *(unsigned short*)((unsigned char*)block->data + offset);
}

// FUNCTION: 0x006EACE0
void Gff4::Block::WriteUInt16(unsigned int offset, unsigned short* value)
{
    *(unsigned short*)((unsigned char*)this->data + offset) = *value;
}
