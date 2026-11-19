// Candidate for 0x00534C80 GraphicsStructures::SpeedTreeForest::ModelGroup::ModelGroup. Check: python tools/daocheck.py <this file>

namespace std {
template<class T>
struct vector {
    int pad[4];
    vector(unsigned int n = 0);
    ~vector() throw();
};
}

namespace GraphicsStructures {
namespace SpeedTreeForest {
class ModelGroup {
public:
    ModelGroup();
    void* model;
    std::vector<unsigned int> instances;
    std::vector<unsigned int> pendingInstances;
    std::vector<unsigned int> thirdList;
    unsigned char anyVisible;
};
}
}

// FUNCTION: 0x00534C80
GraphicsStructures::SpeedTreeForest::ModelGroup::ModelGroup() : model(0)
{
    anyVisible = 0;
}
