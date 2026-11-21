#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <vector>

namespace std {
template<> class vector<NxSweepQueryHit> {
public:
    int pad[3];
    void push_back(const NxSweepQueryHit& value);
};
}
namespace Physics {
namespace PhysicsScene {
template<class T> class PhysicsEntityReport {
public:
    virtual bool onEvent(unsigned count, T* hits);
    virtual ~PhysicsEntityReport();
    virtual unsigned GetObjectId(T hit);
    std::vector<T> data;
    int unk10;
    std::vector<unsigned>* unk14;
};
}
}
// FUNCTION: 0x008278E0
bool Physics::PhysicsScene::PhysicsEntityReport<NxSweepQueryHit>::onEvent(unsigned count, NxSweepQueryHit* hits)
{
    for (unsigned i = 0; i < count; ++i) {
        bool found = false;
        if (unk14) {
            unsigned id = GetObjectId(hits[i]);
            for (std::vector<unsigned>::iterator it = unk14->begin(); it != unk14->end(); ++it) {
                if (id == *it) found = true;
            }
        }
        if (!found) data.push_back(hits[i]);
    }
    return true;
}
