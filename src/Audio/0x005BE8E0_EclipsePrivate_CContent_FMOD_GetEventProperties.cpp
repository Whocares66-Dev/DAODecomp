#include <windows.h>

namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
}

namespace FMOD {
class Event {
public:
    static int __stdcall getNumProperties(Event* ev, int* count);
    static int __stdcall getPropertyByIndex(Event* ev, int index, void* value, bool flag);
};
}

namespace EclipsePrivate {
class CContent_FMOD {
public:
    char pad0[0xa8];
    FMOD::Event* unkA8;
    bool GetEventProperties(int* out, bool flag);
};
}

// FUNCTION: 0x005BE8E0
bool EclipsePrivate::CContent_FMOD::GetEventProperties(int* out, bool flag)
{
    int i;
    int count = 0;
    int result;
    int lc;
    if (unkA8 != 0) {
        result = FMOD::Event::getNumProperties(unkA8, &count);
        if (result == 0) {
            for (i = 0; i < count; ++i) {
                switch (i) {
                case 0:
                    FMOD::Event::getPropertyByIndex(unkA8, 0, out, flag);
                    break;
                case 1:
                    FMOD::Event::getPropertyByIndex(unkA8, 1, out + 1, flag);
                    break;
                default:
                    break;
                case 3:
                    FMOD::Event::getPropertyByIndex(unkA8, 3, out + 2, flag);
                    break;
                case 0xb:
                    FMOD::Event::getPropertyByIndex(unkA8, 0xb, out + 3, flag);
                    break;
                case 0xc:
                    FMOD::Event::getPropertyByIndex(unkA8, 0xc, out + 4, false);
                    break;
                case 0xe: {
                    int la;
                    out[5] = 0;
                    FMOD::Event::getPropertyByIndex(unkA8, 0xe, &la, flag);
                    if (la & 0x10) {
                        out[5] = 1;
                    }
                    break;
                }
                case 0x10: {
                    unsigned int lb;
                    *(float*)&out[7] = -1.0f;
                    *(float*)&out[8] = -1.0f;
                    FMOD::Event::getPropertyByIndex(unkA8, 0x10, &lb, flag);
                    if ((lb & 0x100000) != 0) {
                        out[6] = 1;
                    } else {
                        out[6] = ~(lb >> 0x14) & 2;
                    }
                    FMOD::Event::getPropertyByIndex(unkA8, 0x11, out + 7, flag);
                    FMOD::Event::getPropertyByIndex(unkA8, 0x12, out + 8, flag);
                    break;
                }
                case 0x13:
                    out[9] = 0;
                    FMOD::Event::getPropertyByIndex(unkA8, 0x13, &lc, flag);
                    if (lc == 0x40000) {
                        out[9] = 1;
                    }
                    break;
                case 0x14:
                    FMOD::Event::getPropertyByIndex(unkA8, 0x14, out + 10, flag);
                    break;
                case 0x15:
                    FMOD::Event::getPropertyByIndex(unkA8, 0x15, out + 11, flag);
                    break;
                case 0x16:
                    FMOD::Event::getPropertyByIndex(unkA8, 0x16, out + 12, flag);
                    break;
                case 0x19:
                    FMOD::Event::getPropertyByIndex(unkA8, 0x19, out + 13, flag);
                    break;
                case 0x24:
                    FMOD::Event::getPropertyByIndex(unkA8, 0x24, out + 17, flag);
                    break;
                case 0x25:
                    FMOD::Event::getPropertyByIndex(unkA8, 0x25, out + 18, flag);
                    break;
                case 0x22:
                    FMOD::Event::getPropertyByIndex(unkA8, 0x22, out + 15, flag);
                    break;
                case 0x26:
                    FMOD::Event::getPropertyByIndex(unkA8, 0x26, out + 16, flag);
                    break;
                case 0x2b:
                    FMOD::Event::getPropertyByIndex(unkA8, 0x2b, out + 19, flag);
                    break;
                case 0x1b:
                    FMOD::Event::getPropertyByIndex(unkA8, 0x1b, out + 14, flag);
                    break;
                }
            }
            return true;
        }
    }
    return false;
}
