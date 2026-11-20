#include <memory>
namespace Animation { class ModelAnimationTree { public: struct Entry { int data[13]; }; }; }
// FUNCTION: 0x00811FD0 std::_Allocate<Animation::ModelAnimationTree::Entry>
void* g_0_0 = (void*)(Animation::ModelAnimationTree::Entry*(*)(unsigned int, Animation::ModelAnimationTree::Entry*))&std::_Allocate<Animation::ModelAnimationTree::Entry>;
