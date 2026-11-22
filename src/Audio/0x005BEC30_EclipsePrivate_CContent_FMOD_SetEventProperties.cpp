#include <windows.h>

namespace std {
struct wstring {
    wstring();
    ~wstring();
    int pad[7];
};
}

namespace FMOD {
class Event {
public:
    static int __stdcall getNumProperties(Event* e, int* count);
    static int __stdcall getPropertyByIndex(Event* e, int index, void* value, int flag);
    static int __stdcall setPropertyByIndex(Event* e, int index, void* value, int flag);
    static int __stdcall stop(Event* e, int flag);
};
}

struct PropArgs {
    int w0;
    float f4;
    float f8;
    float fC;
    int pad10;
    float f14;
    float f18;
    float f1C;
    float f20;
    int f24;
    float f28;
    float f2C;
    float f30;
    float f34;
    int pad38[3];
    int f44;
    int f48;
};

namespace EclipsePrivate {
class CContent_FMOD {
public:
    int pad0[0x2A];
    FMOD::Event* unkA8;
    std::wstring wsC;
    int unkC8;
    unsigned char unkCC;
    unsigned char unkCD;
    char pad3[2];
    float unkD0;
    float unkD4;
    float unkD8;
    int unkDC;
    bool SetEventProperties(const PropArgs* a);
};
}

// FUNCTION: 0x005BEC30
bool EclipsePrivate::CContent_FMOD::SetEventProperties(const PropArgs* a)
{
    int count = 0;
    if (unkA8 != 0 && FMOD::Event::getNumProperties(unkA8, &count) == 0)
    {
        for (int i = 0; i < count; ++i)
        {
            switch (i)
            {
            case 1:
            {
                float tmp = -1.0f;
                FMOD::Event::getPropertyByIndex(unkA8, i, &tmp, 1);
                if (tmp != a->f4)
                    FMOD::Event::setPropertyByIndex(unkA8, i, (void*)&a->f4, 1);
                break;
            }
            case 0x12:
            {
                int flags;
                FMOD::Event::getPropertyByIndex(unkA8, 0x10, &flags, 1);
                float v = a->f20;
                if (flags & 0x4000000)
                {
                    float one = 1.0f;
                    FMOD::Event::getPropertyByIndex(unkA8, i, &one, 0);
                    v = v / one;
                }
                FMOD::Event::setPropertyByIndex(unkA8, i, &v, 1);
                break;
            }
            case 0x11:
            {
                float zero = 0.0f;
                if (a->f1C >= zero)
                    FMOD::Event::setPropertyByIndex(unkA8, i, (void*)&a->f1C, 1);
                break;
            }
            case 3:
                FMOD::Event::setPropertyByIndex(unkA8, i, (void*)&a->f8, 1);
                unkD0 = a->f8;
                break;
            case 0x24:
            {
                int v = 0;
                FMOD::Event::getPropertyByIndex(unkA8, i, &v, 1);
                if (v != a->f44)
                {
                    FMOD::Event::stop(unkA8, 1);
                    FMOD::Event::setPropertyByIndex(unkA8, i, (void*)&a->f44, 1);
                }
                break;
            }
            case 0x25:
            {
                int v = 0;
                FMOD::Event::getPropertyByIndex(unkA8, i, &v, 1);
                if (v != a->f48)
                {
                    FMOD::Event::stop(unkA8, 1);
                    FMOD::Event::setPropertyByIndex(unkA8, i, (void*)&a->f48, 1);
                }
                break;
            }
            case 0x14:
                FMOD::Event::setPropertyByIndex(unkA8, i, (void*)&a->f28, 1);
                break;
            case 0x15:
                FMOD::Event::setPropertyByIndex(unkA8, i, (void*)&a->f2C, 1);
                break;
            case 0x16:
                FMOD::Event::setPropertyByIndex(unkA8, i, (void*)&a->f30, 1);
                break;
            case 0xb:
                FMOD::Event::setPropertyByIndex(unkA8, i, (void*)&a->fC, 1);
                break;
            case 0x19:
                FMOD::Event::setPropertyByIndex(unkA8, i, (void*)&a->f34, 1);
                break;
            case 0x13:
                { int mode = 0x80000; if (a->f24 == 1) mode = 0x40000; FMOD::Event::setPropertyByIndex(unkA8, i, &mode, 1); }
                break;
            }
        }
        return true;
    }
    return false;
}


