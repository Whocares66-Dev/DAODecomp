namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

namespace EC {
namespace Cutscene {
namespace Actor {
class Action {
public:
    ~Action();
    int vfpad;
    float start;
    float stop;
    unsigned char type;
    unsigned char category;
    void* actor;
    bool firstFrame;
    void* curvesBegin;
    void* curvesEnd;
    void* curvesCap;
    int pad24;
};

class ActionJumpToPlace : public Action {
public:
    ~ActionJumpToPlace();
    std::wstring name28;
    std::wstring name44;
};

// FUNCTION: 0x007DC690
ActionJumpToPlace::~ActionJumpToPlace()
{
}
}
}
}
