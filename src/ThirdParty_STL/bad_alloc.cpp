#include "../../include/std/bad_alloc.h"

// Emit the VC8 vftable and its virtual destructor.
void construct_bad_alloc(void* storage) { new (storage) std::bad_alloc(); }

// From src/ThirdParty_STL/0x00401060_std_bad_alloc_bad_alloc.cpp
// FUNCTION: 0x00401060 std::bad_alloc::~bad_alloc
