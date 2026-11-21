#include <xmmintrin.h>
#include <string.h>

namespace Math {
__declspec(align(16)) struct Vector4f { float x, y, z, w; };
}

namespace EC {

class ChunkManager;

class IRoomLayout;

class IRoomLayout {};

class CExteriorChunk : public IRoomLayout {
public:
    void BuildTreeForests(ChunkManager* cm);
};

class ChunkManager {
public:
    char pad0[0x7C];
    int layoutType;
    char pad1[0x424 - 0x80];
    IRoomLayout** roomLayouts;
    int roomLayoutCount;
    char pad2[0x510 - 0x42C];
    bool flag510;
    char pad3[0x550 - 0x511];
    Math::Vector4f streamPoint;

    void LoadSkydome();
    void LoadWind();
    void LoadTrees();
    void LoadLayoutChunk();
    void Update();
    void LoadStatic(const Math::Vector4f& viewPoint);
};

}

// FUNCTION: 0x005CA590
void EC::ChunkManager::LoadStatic(const Math::Vector4f& viewPoint)
{
    if (this->flag510 == 1) {
        LoadSkydome();
        LoadWind();
        if (this->layoutType == 1) {
            LoadTrees();
            LoadLayoutChunk();
            unsigned int i; memset(&i, 0, sizeof(i));
            while (i < this->roomLayoutCount) {
                IRoomLayout** slot = &this->roomLayouts[i];
                if (*slot != 0) {
                    static_cast<CExteriorChunk*>(*slot)->BuildTreeForests(this);
                }
                ++i;
            }
        }
        __m128 v = *(__m128*)&viewPoint;
        *(__m128*)&this->streamPoint = v;
        Update();
    }
}
