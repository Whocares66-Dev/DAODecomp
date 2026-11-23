#ifndef INC_GFXRANDOM_H
#define INC_GFXRANDOM_H

#include "GTypes.h"

class GFxRandom;

class GFxRandom
{
    public:

    static UInt32 GSTDCALL NextRandom();
    static void GSTDCALL SeedRandom(UInt32 seed);
    static Float GSTDCALL GetUnitFloat();

    enum RandomConstants {
        Random_SeedCount = 8
    };

    class Generator
    {
        public:
        UInt32 Q[Random_SeedCount];
        UInt32 C;
        UInt32 I;

        public:
        Generator();
        void SeedRandom(UInt32 seed);
        UInt32 NextRandom();
        Float GetUnitFloat();
    };

};

#endif
