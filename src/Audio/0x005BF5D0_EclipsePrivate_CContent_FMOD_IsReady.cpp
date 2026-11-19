namespace FMOD {
class Event {
public:
    int __stdcall getState(unsigned int* state);
};
}

namespace EclipsePrivate {
class CContent_FMOD {
public:
    int pad0[0x2A];
    FMOD::Event* unkA8;
    bool IsReady();
};
}

// FUNCTION: 0x005BF5D0
bool EclipsePrivate::CContent_FMOD::IsReady()
{
    if (unkA8 != 0) {
        unsigned int state;
        if (unkA8->getState(&state) == 0) {
            unsigned char s = (unsigned char)state;
            if (!(s & 6)) {
                if (s & 1)
                    return true;
            }
        }
    }
    return false;
}
