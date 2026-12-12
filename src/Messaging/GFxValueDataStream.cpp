#include "PCH/GUIPCH.h"
#include "Messages/GFxValueDataStream.h"
#include "ECBase/ECString.h"
#include "gfx/GFxPlayer.h"

// From src/Messaging/0x00527080_Messages_GFxValueDataStream_SetValues.cpp
// FUNCTION: 0x00527080
void Messages::GFxValueDataStream::SetValues(const GFxValue *values, unsigned int count)
{
    this->values = values;
    this->count = count;
    index = 0;
}

// From src/Messaging/0x005270A0_Messages_GFxValueDataStream_ReadWString.cpp
// FUNCTION: 0x005270A0
void Messages::GFxValueDataStream::ReadString(ECBase::ECString *out)
{
    unsigned int i = this->index;
    if (i < this->count)
    {
        out->Assign(this->values[i].GetStringW());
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

namespace Messages
{
// From src/Messaging/0x005270F0_Messages_GFxValueDataStream_ReadBool.cpp
// FUNCTION: 0x005270F0
void GFxValueDataStream::ReadBool(bool *out)
{
    if (index < count)
    {
        *out = values[index].GetBool();
        index = index + 1;
    }
}
} // namespace Messages

// From src/Messaging/0x00527110_Messages_GFxValueDataStream_ReadUInt8.cpp
// FUNCTION: 0x00527110
void Messages::GFxValueDataStream::ReadUInt8(unsigned char *out)
{
    unsigned int i = this->index;
    if (i < this->count)
    {
        double v = this->values[i].GetNumber();
        *out = static_cast<unsigned char>(static_cast<int>(v));
        this->index = this->index + 1;
    }
}

// From src/Messaging/0x00527160_Messages_GFxValueDataStream_ReadInt16.cpp
// FUNCTION: 0x00527160
void Messages::GFxValueDataStream::ReadInt16(short *out)
{
    if (this->index < this->count)
    {
        *out = static_cast<short>(this->values[this->index].GetNumber());
        this->index = this->index + 1;
    }
}

// From src/Messaging/0x00527190_Messages_GFxValueDataStream_ReadUInt16.cpp
// FUNCTION: 0x00527190
void Messages::GFxValueDataStream::ReadUInt16(unsigned short *out)
{
    if (this->index < this->count)
    {
        *out = static_cast<unsigned short>(static_cast<int>(this->values[this->index].GetNumber()));
        this->index = this->index + 1;
    }
}

// From src/Messaging/0x005271E0_Messages_GFxValueDataStream_ReadInt32.cpp
// FUNCTION: 0x005271E0
void Messages::GFxValueDataStream::ReadInt32(int *out)
{
    unsigned int i = this->index;
    if (i < this->count)
    {
        *out = static_cast<int>(this->values[i].GetNumber());
        this->index = this->index + 1;
    }
}

// From src/Messaging/0x00527210_Messages_GFxValueDataStream_ReadUInt32.cpp
// FUNCTION: 0x00527210
void Messages::GFxValueDataStream::ReadUInt32(unsigned int *out)
{
    unsigned int i = this->index;
    if (i < this->count)
    {
        *out = static_cast<unsigned int>(this->values[i].GetNumber());
        this->index = this->index + 1;
    }
}

namespace Messages
{
// From src/Messaging/0x00527260_Messages_GFxValueDataStream_ReadFloat.cpp
// FUNCTION: 0x00527260
void GFxValueDataStream::ReadFloat(float *out)
{
    unsigned int i = index;
    if (i < count)
    {
        *out = static_cast<float>(values[i].GetNumber());
        index = index + 1;
    }
}
} // namespace Messages

// FUNCTION: 0x00527280 Messages::GFxValueDataStream::`scalar deleting destructor'

Messages::GFxValueDataStream::~GFxValueDataStream()
{
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool Messages::GFxValueDataStream::vf04()
{
    return true;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Messages::GFxValueDataStream::ReadFloat4(float *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Messages::GFxValueDataStream::ReadInt2(int *)
{
}

// the exe folds this body with ReadString (0x005270A0)
void Messages::GFxValueDataStream::ReadLine(ECBase::ECString *out)
{
    unsigned int i = this->index;
    if (i < this->count)
    {
        out->Assign(this->values[i].GetStringW());
        this->index = this->index + 1;
    }
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Messages::GFxValueDataStream::ReadInt4(int *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Messages::GFxValueDataStream::ReadWChar(wchar_t *)
{
}
