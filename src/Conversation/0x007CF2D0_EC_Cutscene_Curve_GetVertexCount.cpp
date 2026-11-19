namespace EC {
namespace Cutscene {
class Curve {
public:
    int GetVertexCount();
private:
    int pad0;        // 0x00
    int* unk04;      // 0x04
};
}
}

// FUNCTION: 0x007CF2D0
int EC::Cutscene::Curve::GetVertexCount()
{
    if (unk04 != 0) {
        return *unk04;
    }
    return 0;
}
