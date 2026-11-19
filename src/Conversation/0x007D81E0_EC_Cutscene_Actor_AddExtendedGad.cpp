namespace std {
template<class T>
struct vector {
    void push_back(const T& value);
};
}

namespace EC {
namespace Cutscene {
struct BlendGadRecord {
    float time;
    float position[3];
    float orientation[4];
    unsigned char flag;
};

class Actor {
public:
    void AddExtendedGad(float time, float* position, float* orientation, unsigned char flag);

    char pad0[0x548];
    std::vector<BlendGadRecord> extendedList;
};
}
}

// FUNCTION: 0x007D81E0
void EC::Cutscene::Actor::AddExtendedGad(float time, float* position, float* orientation, unsigned char flag)
{
    BlendGadRecord rec;
    rec.time = time;
    rec.orientation[0] = orientation[0];
    rec.orientation[1] = orientation[1];
    rec.orientation[2] = orientation[2];
    rec.orientation[3] = orientation[3];
    rec.flag = flag;
    rec.position[0] = position[0];
    rec.position[1] = position[1];
    rec.position[2] = position[2];
    extendedList.push_back(rec);
}
