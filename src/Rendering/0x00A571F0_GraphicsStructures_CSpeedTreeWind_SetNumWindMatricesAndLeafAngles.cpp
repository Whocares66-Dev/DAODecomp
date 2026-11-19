namespace GraphicsStructures {

class CSpeedTreeWind {
public:
    class WindInstance {
    public:
        void SetMatrixAndLeafAngleCounts(int numWindMatrices, int numLeafAngles);
    };
    char pad0[0x2C];
    int windMatrixCount;
    int leafAngleCount;
    char pad1[0xD0 - 0x34];
    WindInstance** windInstances;
    unsigned int windInstanceCount;
    void SetNumWindMatricesAndLeafAngles(int matrices, int leafAngles);
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    static ECDynArray s_default;
};
}

// FUNCTION: 0x00A571F0
void GraphicsStructures::CSpeedTreeWind::SetNumWindMatricesAndLeafAngles(int matrices, int leafAngles)
{
    if (matrices < 1) {
        matrices = 1;
    } else if (matrices > 7) {
        matrices = 7;
    }
    if (leafAngles < 1) {
        leafAngles = 1;
    }
    unsigned int count = windInstanceCount;
    unsigned int i = 0;
    windMatrixCount = matrices;
    leafAngleCount = leafAngles;
    if (count > 0) {
        do {
            WindInstance** p;
            if (i >= windInstanceCount) {
                p = (WindInstance**)&ECBase::ECDynArray<WindInstance*>::s_default;
            } else {
                p = windInstances + i;
            }
            if (*p != 0) {
                (*p)->SetMatrixAndLeafAngleCounts(windMatrixCount, leafAngleCount);
            }
            ++i;
        } while (i < count);
    }
}
