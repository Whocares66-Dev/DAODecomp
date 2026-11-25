#include "Animation/ModelAnimationTree.h"


using namespace Animation;

// FUNCTION: 0x008136C0
void ModelAnimationTree::Entry::SetPreviousTime(float* seconds)
{
	double t = (double)*seconds * 65535.0;
	double r = t / (double)GetClipLength();
	previousTime = (unsigned short)(int)r;
}
