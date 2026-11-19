namespace FMOD {
class DSP {
public:
    static int __stdcall setBypass(DSP* dsp, bool bypass);
};
}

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
        FMOD::DSP::setBypass(dsp, true);
    }
}
