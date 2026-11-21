// Candidate for 0x007CBF30 MeleeRing::MeleeRing.

namespace Math {
struct Vector4f {
    float x, y, z, w;
    Vector4f() : x(0.0f), y(0.0f), z(0.0f) {}
};
}

namespace Core {
template<class T> struct ListQueue {
    int pad[4];
    ListQueue(int allocator);
    ~ListQueue() throw();
};
}

template<class T> class FixedArray {
public:
    int pad[2];
    FixedArray(unsigned int count);
    ~FixedArray() throw();
};

class MeleeRing {
public:
    Math::Vector4f centre;
    float radius;
    float degreesPerPlace;
    int countIndex;
    float disabledStart;
    float disabledEnd;
    float offset;
    bool updateAlways;
    int crustId;
    Core::ListQueue<unsigned int> claimants;
    FixedArray<unsigned int> corners;
    FixedArray<unsigned int> places;
    MeleeRing();
};

// FUNCTION: 0x007CBF30
MeleeRing::MeleeRing() : disabledStart(0.0f), disabledEnd(0.0f), claimants(0), corners(0), places(0)
{
    radius = 0.0f;
    countIndex = 0;
    offset = 0.0f;
    updateAlways = false;
    crustId = 0;
}

