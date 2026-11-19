// Candidate for 0x0069E690 CCCreature::SwingIsMainHand.

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    wchar_t buf[8];
    unsigned int size;
    unsigned int res;
    unsigned int extra;
};
}

namespace ECBase {
class ECString {
public:
    int Find(const wchar_t* s, int pos);
};
}

class CCCreature {
public:
    bool SwingIsMainHand(void* event);
};

// FUNCTION: 0x0069E690
bool CCCreature::SwingIsMainHand(void* event)
{
    std::wstring text(*(const wchar_t**)((char*)event + 0x1c));
    int found = ((ECBase::ECString*)&text)->Find(L"|Left", 0);
    return found == -1;
}
