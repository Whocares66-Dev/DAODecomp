namespace std {
template<class T> class vector {
public:
    void push_back(const T& value);
};
}

namespace EC {
namespace Cutscene {
class Actor {
public:
    struct BlendGadRecord {
        float weight;
        float position[3];
        float orientation[4];
        bool flag;
    };

    void AddBlendGad(float weight, float* position, float* orientation);

    int pad0[0x538 / 4];
    std::vector<BlendGadRecord> blendList;
};
}
}

// FUNCTION: 0x007D8180
void EC::Cutscene::Actor::AddBlendGad(float weight, float* position, float* orientation)
{
    BlendGadRecord rec;
    rec.weight = weight;
    rec.orientation[0] = orientation[0];
    rec.orientation[1] = orientation[1];
    rec.orientation[2] = orientation[2];
    rec.orientation[3] = orientation[3];
    rec.flag = false;
    rec.position[0] = position[0];
    rec.position[1] = position[1];
    rec.position[2] = position[2];
    blendList.push_back(rec);
}
