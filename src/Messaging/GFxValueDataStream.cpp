#include "Messages/GFxValueDataStream.h"
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)

namespace ECBase
{
}

int _ftol2_sse();

// From src/Messaging/0x00527080_Messages_GFxValueDataStream_SetValues.cpp
// FUNCTION: 0x00527080
void Messages::GFxValueDataStream::SetValues(void *values, unsigned int count)
{
    this->values = (char *)values;
    this->count = count;
    index = 0;
}

// From src/Messaging/0x005270A0_Messages_GFxValueDataStream_ReadWString.cpp
// FUNCTION: 0x005270A0
void Messages::GFxValueDataStream::ReadString(void *out)
{
    unsigned int i = this->index;
    if (i < this->count)
    {
        reinterpret_cast<ECBase::ECString *>(out)->Assign(this->entries[i].str);
        this->index = this->index + 1;
    }
}

// From
// src/Messaging/0x005270D0_Messages_GFxValueDataStream_GFxValueDataStream.cpp
// FUNCTION: 0x005270D0
Messages::GFxValueDataStream::GFxValueDataStream()
{
    values = 0;
    count = 0;
    index = 0;
}

// From src/Messaging/0x005270F0_Messages_GFxValueDataStream_ReadBool.cpp
// FUNCTION: 0x005270F0
namespace Messages
{
void GFxValueDataStream::ReadBool(void *out)
{
    if (index < count)
    {
        *(unsigned char *)out = *(unsigned char *)&entries[index].value;
        index = index + 1;
    }
}
} // namespace Messages

// From src/Messaging/0x00527110_Messages_GFxValueDataStream_ReadUInt8.cpp
// FUNCTION: 0x00527110
void Messages::GFxValueDataStream::ReadUInt8(void *out)
{
    unsigned int i = this->index;
    if (i < this->count)
    {
        double v = this->entries[i].value;
        *(unsigned char *)out = (unsigned char)(int)v;
        this->index = this->index + 1;
    }
}

// From src/Messaging/0x00527160_Messages_GFxValueDataStream_ReadInt16.cpp
// FUNCTION: 0x00527160
void Messages::GFxValueDataStream::ReadInt16(void *out)
{
    if (this->index < this->count)
    {
        *(short *)out = (short)this->entries[this->index].value;
        this->index = this->index + 1;
    }
}

// From src/Messaging/0x00527190_Messages_GFxValueDataStream_ReadUInt16.cpp
// FUNCTION: 0x00527190
void Messages::GFxValueDataStream::ReadUInt16(void *out)
{
    if (this->index < this->count)
    {
        *(unsigned short *)out = (unsigned short)(int)this->entries[this->index].value;
        this->index = this->index + 1;
    }
}

// From src/Messaging/0x005271E0_Messages_GFxValueDataStream_ReadInt32.cpp
// FUNCTION: 0x005271E0
void Messages::GFxValueDataStream::ReadInt32(void *out)
{
    unsigned int i = this->index;
    if (i < this->count)
    {
        *(int *)out = (int)this->entries[i].value;
        this->index = this->index + 1;
    }
}

// From src/Messaging/0x00527210_Messages_GFxValueDataStream_ReadUInt32.cpp
// FUNCTION: 0x00527210
void Messages::GFxValueDataStream::ReadUInt32(void *out)
{
    unsigned int i = this->index;
    if (i < this->count)
    {
        *(unsigned int *)out = (unsigned int)this->entries[i].value;
        this->index = this->index + 1;
    }
}

// From src/Messaging/0x00527260_Messages_GFxValueDataStream_ReadFloat.cpp
// FUNCTION: 0x00527260
namespace Messages
{
void GFxValueDataStream::ReadFloat(void *out)
{
    unsigned int i = index;
    if (i < count)
    {
        *(float *)out = (float)entries[i].value;
        index = index + 1;
    }
}
} // namespace Messages

Messages::GFxValueDataStream::~GFxValueDataStream()
{
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool Messages::GFxValueDataStream::vf04()
{
    return true;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Messages::GFxValueDataStream::ReadFloat4(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Messages::GFxValueDataStream::ReadInt2(void *)
{
}

// the exe folds this body with ReadString (0x005270A0)
void Messages::GFxValueDataStream::ReadLine(void *out)
{
    unsigned int i = this->index;
    if (i < this->count)
    {
        reinterpret_cast<ECBase::ECString *>(out)->Assign(this->entries[i].str);
        this->index = this->index + 1;
    }
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Messages::GFxValueDataStream::ReadInt4(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Messages::GFxValueDataStream::ReadWChar(void *)
{
}
