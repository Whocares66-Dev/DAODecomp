namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad[3];
    wstring();
    ~wstring();
};
}

namespace ECBase {
namespace ECString {
void Format(std::wstring* dest, unsigned short* format, ...);
}
}

class CCAreaOfEffectObject {
public:
    int pad0[0x48c / 4];
    unsigned short* stateAnimIds;
    int SetStateAnimation(unsigned short state, unsigned char index);
};

// FUNCTION: 0x007E4680
int CCAreaOfEffectObject::SetStateAnimation(unsigned short state, unsigned char index)
{
    std::wstring s;
    this->stateAnimIds[index] = state;
    ECBase::ECString::Format(&s, (unsigned short*)L"anim_%2.2d", (unsigned int)state);
    return 0;
}
