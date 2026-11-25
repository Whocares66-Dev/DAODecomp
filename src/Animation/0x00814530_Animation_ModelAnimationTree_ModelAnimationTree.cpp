#include "Animation/ModelAnimationTree.h"
#include <vector>
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointer.h"
namespace Multithreading {
}





template<> std::vector<Animation::ModelAnimationTree::Entry>::~vector();
template<> __declspec(noinline) void std::vector<void*>::_Tidy() throw();
using namespace Animation;

// FUNCTION: 0x00814530
ModelAnimationTree::~ModelAnimationTree()
{
}
