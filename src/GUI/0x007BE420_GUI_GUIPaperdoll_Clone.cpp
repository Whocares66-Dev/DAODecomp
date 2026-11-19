// Candidate for 0x007BE420 GUI::GUIPaperdoll::Clone.

namespace SmartData {
class SmartObject {
public:
};
}

namespace GUI {
// keeps its own GUIPaperdoll: DIFFERS 0x007be420 GUI::GUIPaperdoll::Clone  (34 bytes, original 109)
class GUIPaperdoll : public SmartData::SmartObject {
public:
    GUIPaperdoll(const GUIPaperdoll& other);
    void* Clone();
    char pad0[0x320];
};
}

// FUNCTION: 0x007BE420
void* GUI::GUIPaperdoll::Clone()
{
    return new GUIPaperdoll(*this);
}
