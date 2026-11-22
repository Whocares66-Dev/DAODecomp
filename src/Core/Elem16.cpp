#include "../../include/Elem16.h"

#include <stddef.h>
namespace {
typedef Elem16 StdLayoutClass0;
typedef char StdOffset0_list0[offsetof(StdLayoutClass0, list0) == 0x0 ? 1 : -1];
typedef char StdOffset0_d[offsetof(StdLayoutClass0, d) == 0xC ? 1 : -1];
typedef char StdOffset0_d_10[offsetof(StdLayoutClass0, d_10) == 0x10 ? 1 : -1];
}

// From src/Core/0x007D7B80_Elem16_Elem16.cpp
// FUNCTION: 0x007D7B80
Elem16::Elem16(const Elem16& src) : list0(src.list0) {
    d = src.d;
}

// From src/Core/0x007D9FF0_Elem16_operator.cpp
// FUNCTION: 0x007D9FF0
Elem16& Elem16::operator=(const Elem16& other) {
    list0 = other.list0;
    d = other.d;
    return *this;
}
