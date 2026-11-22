#include "CEzLcd.h"

// These two methods are declared under these names in their implementation files.
class FUN_008988A0_Class {
public:
    int FUN_008988A0(int mode, int index);
};

struct Object {
    int FUN_008974F0(int mode);
};

// Tries the requested LCD mode, then tries the fallback modes in priority order.
// FUNCTION: 0x00897530
int CEzLcd::FUN_00897530(int mode)
{
    unk338 = mode;
    if (reinterpret_cast<FUN_008988A0_Class&>(lcdOutput).FUN_008988A0(mode, 0)) {
        if (unk334 != mode && !reinterpret_cast<Object*>(this)->FUN_008974F0(mode)) {
            unk334 = mode;
            return 0;
        }
    } else {
        if (reinterpret_cast<FUN_008988A0_Class&>(lcdOutput).FUN_008988A0(8, 0)) {
            if (unk334 != 8 && !reinterpret_cast<Object*>(this)->FUN_008974F0(8)) unk334 = 8;
        }
        else if (reinterpret_cast<FUN_008988A0_Class&>(lcdOutput).FUN_008988A0(4, 0)) {
            if (unk334 != 4 && !reinterpret_cast<Object*>(this)->FUN_008974F0(4)) unk334 = 4;
        }
        else if (reinterpret_cast<FUN_008988A0_Class&>(lcdOutput).FUN_008988A0(1, 0)) {
            if (unk334 != 1 && !reinterpret_cast<Object*>(this)->FUN_008974F0(1)) unk334 = 1;
        }
        else if (reinterpret_cast<FUN_008988A0_Class&>(lcdOutput).FUN_008988A0(2, 0)) {
            if (unk334 != 2 && !reinterpret_cast<Object*>(this)->FUN_008974F0(2)) unk334 = 2;
        }
        else if (reinterpret_cast<FUN_008988A0_Class&>(lcdOutput).FUN_008988A0(0x80000000, 0)) {
            if (unk334 != 0x80000000 && !reinterpret_cast<Object*>(this)->FUN_008974F0(0x80000000)) unk334 = 0x80000000;
        }
    }
    return 0x80004005;
}
