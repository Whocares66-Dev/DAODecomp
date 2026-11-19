namespace GraphicsStructures {

class SpeedTreeModel {
public:
    int pad0[0x1bc / 4];
    unsigned int flags;
    void SetEnabled(bool enabled);
};

// FUNCTION: 0x0052C070
void SpeedTreeModel::SetEnabled(bool enabled)
{
    if (enabled) {
        flags = flags & 0xfbffffff;
        return;
    }
    flags = flags | 0x4000000;
    return;
}

}
