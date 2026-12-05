#include "PCH/ResourcesPCH.h"
#include "Gff4/Field.h"
#include "Endian.h"

// From src/Resources/0x0062F0C0_Gff4_Field_StoreFloat.cpp
// FUNCTION: 0x0062F0C0
void Gff4::Field::StoreFloat(int baseOffset, float *value)
{
    *(float *)(baseOffset + offset) = *value;
}
