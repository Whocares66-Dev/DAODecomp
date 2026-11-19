#include <windows.h>

namespace FMOD {
class DSP {
public:
    static int __stdcall getNumParameters(DSP* dsp, int* count);
    static int __stdcall setParameter(DSP* dsp, int index, float value);
};
}

struct ReverbProps {
    char pad0[0x10];
    int a10;
    int a14;
    int a18;
    float a1c;
    float a20;
    char pad24[4];
    int a28;
    float a2c;
    char pad30[0x0c];
    int a3c;
    float a40;
    char pad44[0x20];
    float a64;
    float a68;
    float a6c;
    float a70;
    float a74;
};

class ReverbChannelGroup {
public:
    char pad0[4];
    FMOD::DSP* dsp;

    bool ApplyToDSP(ReverbProps* props, float value);
};

// FUNCTION: 0x005BFC70
bool ReverbChannelGroup::ApplyToDSP(ReverbProps* props, float value)
{
    int count;
    if (dsp == 0)
        return false;
    if (FMOD::DSP::getNumParameters(dsp, &count) != 0)
        return false;
    for (int i = 0; i < count; ++i) {
        switch (i) {
        case 0:
            FMOD::DSP::setParameter(dsp, i, value);
            break;
        case 1:
            FMOD::DSP::setParameter(dsp, i, (float)props->a10);
            break;
        case 2:
            FMOD::DSP::setParameter(dsp, i, (float)props->a14);
            break;
        case 3:
            FMOD::DSP::setParameter(dsp, i, props->a6c);
            break;
        case 4:
            FMOD::DSP::setParameter(dsp, i, props->a1c);
            break;
        case 5:
            FMOD::DSP::setParameter(dsp, i, props->a20);
            break;
        case 6:
            FMOD::DSP::setParameter(dsp, i, (float)props->a28);
            break;
        case 7:
            FMOD::DSP::setParameter(dsp, i, props->a2c);
            break;
        case 8:
            FMOD::DSP::setParameter(dsp, i, (float)props->a3c);
            break;
        case 9:
            FMOD::DSP::setParameter(dsp, i, props->a40);
            break;
        case 10:
            FMOD::DSP::setParameter(dsp, i, props->a70);
            break;
        case 11:
            FMOD::DSP::setParameter(dsp, i, props->a74);
            break;
        case 12:
            FMOD::DSP::setParameter(dsp, i, props->a64);
            break;
        case 13:
            FMOD::DSP::setParameter(dsp, i, (float)props->a18);
            break;
        case 14:
            FMOD::DSP::setParameter(dsp, i, props->a68);
            break;
        default:
            break;
        }
    }
    return true;
}
