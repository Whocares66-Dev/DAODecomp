#ifndef WIN32
#define WIN32
#endif
#include <fmod.hpp>

namespace std {
class wstring {
public:
    ~wstring();
};
}

class ReverbChannelGroup {
public:
    int unk0;
    FMOD::DSP* dsp;
    std::wstring name;
    ~ReverbChannelGroup();
};

// FUNCTION: 0x005BFAE0
ReverbChannelGroup::~ReverbChannelGroup()
{
    if (dsp != 0) {
        dsp->setBypass(true);
    }
}
