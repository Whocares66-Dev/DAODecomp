#include <vector>


class SharedCharacterStage {
public:
    char pad0[0x6ec];
    std::vector<unsigned int> objects;
    std::vector<unsigned int> GetObjectList();
};

// FUNCTION: 0x0076AE60
std::vector<unsigned int> SharedCharacterStage::GetObjectList()
{
    return objects;
}
