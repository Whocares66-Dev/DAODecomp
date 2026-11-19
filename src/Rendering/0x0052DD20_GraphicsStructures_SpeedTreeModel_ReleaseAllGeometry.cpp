namespace GraphicsStructures {

class SpeedTreeModel {
public:
    void ReleaseGeometry(unsigned int kind);
    void ReleaseAllGeometry();
};

// FUNCTION: 0x0052DD20
void SpeedTreeModel::ReleaseAllGeometry()
{
    ReleaseGeometry(1);
    ReleaseGeometry(2);
    ReleaseGeometry(4);
    ReleaseGeometry(8);
    ReleaseGeometry(0x100);
}

}
