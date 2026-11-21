#include <vector>
namespace Animation {
class ModelAnimationTree {
public:
    struct Entry {
        int data[13];
        ~Entry();
    };
};
}
// FUNCTION: 0x00812710 std::vector<Animation::ModelAnimationTree::Entry>::resize
template class std::vector<Animation::ModelAnimationTree::Entry>;
