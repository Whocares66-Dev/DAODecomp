// Candidate for 0x007B19F0 Rec40::Rec40(const Rec40&).

#include <string>
#include "Rec40.h"



// FUNCTION: 0x007B19F0
Rec40::Rec40(const Rec40& src) : str00(src.str00), str1C(src.str1C) {
    unk38 = src.unk38;
    unk3C = src.unk3C;
}
