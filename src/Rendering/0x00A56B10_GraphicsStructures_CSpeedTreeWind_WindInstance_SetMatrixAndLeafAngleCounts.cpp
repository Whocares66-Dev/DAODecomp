namespace Core {
class PointerArray {
public:
    void Free();
    int pad[3];
};
}

namespace Math {
class Matrix4x4fArray {
public:
    void Clear();
    void Resize(unsigned int count);
    int pad[2];
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    void Resize(unsigned int count);
};
}

namespace GraphicsStructures {

class CSpeedTreeWind {
public:
    class WindInstance;
};

class CSpeedTreeWind::WindInstance {
public:
    int pad0[0x18 / 4];
    Core::PointerArray field_0x18;
    Core::PointerArray field_0x24;
    Core::PointerArray rockAngles;
    Core::PointerArray rustleAngles;
    int pad1[(0x88 - 0x48) / 4];
    Math::Matrix4x4fArray windMatrices;
    Math::Matrix4x4fArray leafAngleMatrices;
    void SetMatrixAndLeafAngleCounts(int numWindMatrices, int numLeafAngles);
};
}

// FUNCTION: 0x00A56B10
void GraphicsStructures::CSpeedTreeWind::WindInstance::SetMatrixAndLeafAngleCounts(int numWindMatrices, int numLeafAngles)
{
    if (numWindMatrices < 1) {
        numWindMatrices = 1;
    } else if (numWindMatrices > 7) {
        numWindMatrices = 7;
    }
    if (numLeafAngles < 1) {
        numLeafAngles = 1;
    }
    windMatrices.Clear();
    windMatrices.Resize(numWindMatrices);
    field_0x18.Free();
    field_0x24.Free();
    ((ECBase::ECDynArray<int>*)&field_0x18)->Resize(numWindMatrices);
    ((ECBase::ECDynArray<int>*)&field_0x24)->Resize(numWindMatrices);
    rockAngles.Free();
    rustleAngles.Free();
    leafAngleMatrices.Clear();
    ((ECBase::ECDynArray<int>*)&rockAngles)->Resize(numLeafAngles);
    ((ECBase::ECDynArray<int>*)&rustleAngles)->Resize(numLeafAngles);
    leafAngleMatrices.Resize(numLeafAngles);
}
