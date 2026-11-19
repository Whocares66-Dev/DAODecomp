// Candidate for 0x005320B0 GraphicsStructures::SpeedTreeForest::GetModelGroupCount.

namespace GraphicsStructures {
class SpeedTreeForest {
public:
    unsigned int GetModelGroupCount();
    int pad0[0x3c / 4];
    int groupBegin;
    int groupEnd;
};
}

// FUNCTION: 0x005320B0
unsigned int GraphicsStructures::SpeedTreeForest::GetModelGroupCount()
{
    int begin = this->groupBegin;
    if (begin == 0)
        return 0;
    return (this->groupEnd - begin) >> 2;
}
