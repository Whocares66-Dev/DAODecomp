#include "Animation/ModelAnimationTree.h"


using namespace Animation;

// FUNCTION: 0x00813670
void ModelAnimationTree::Entry::SetTime(float* seconds)
{
	double t = (double)*seconds * 65535.0;
	double r = t / (double)GetClipLength();
	playhead = (unsigned short)(int)r;
}
