// Candidate for 0x0052CC50 GraphicsStructures::SpeedTreeModel::IsEnabled. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {

class SpeedTreeModel {
public:
    int pad0[0x1bc / 4];
    unsigned int flags;
    bool IsEnabled() const;
};

// FUNCTION: 0x0052CC50
bool SpeedTreeModel::IsEnabled() const
{
    unsigned char r = (unsigned char)(flags >> 0x1a);
    r = ~r;
    r = r & 1;
    return r;
}

}
