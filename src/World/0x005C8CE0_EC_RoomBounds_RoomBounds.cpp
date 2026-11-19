// Candidate for 0x005C8CE0 EC::RoomBounds::RoomBounds.

extern const wchar_t DAT_00ADEF14[];

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace EC {
struct RoomBoundsBase {
    float f0;
    float f1;
    float f2;
    float f3;
    float f4;
    float f5;
    RoomBoundsBase() {
        f0 = 0.0f;
        f1 = 0.0f;
        f2 = 0.0f;
        f3 = 0.0f;
        f4 = 0.0f;
        f5 = 0.0f;
    }
};

class RoomBounds : public RoomBoundsBase {
public:
    RoomBounds();
    std::wstring name;
};
}

// FUNCTION: 0x005C8CE0
EC::RoomBounds::RoomBounds() : name(DAT_00ADEF14)
{
}
