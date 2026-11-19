// Candidate for 0x007BE420 GUI::GUIPaperdoll::Clone.

namespace SmartData {
class SmartObject {
public:
};
}

namespace GUI {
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
