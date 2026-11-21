#include "../../include/ILodRecycler.h"

ILodRecycler* ILodRecycler::s_instance;

// From src/Rendering/0x00616F50_ILodRecycler_ILodRecycler.cpp
// FUNCTION: 0x00616F50
ILodRecycler::~ILodRecycler() {}

// From src/Rendering/0x00A64620_ILodRecycler_ILodRecycler.cpp
// FUNCTION: 0x00A64620
ILodRecycler::ILodRecycler()
{
    s_instance = this;
}
