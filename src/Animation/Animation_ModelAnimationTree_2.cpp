#include "Animation/ModelAnimationTree.h"
#include "GraphicsStructures/Object.h"
#include "Animation/WeightTween.h"  // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointer.h"

using namespace Animation;

namespace Multithreading {
}





using namespace Animation;

// From src/Animation/0x00811BE0_Animation_ModelAnimationTree_Entry_Advance.cpp
// FUNCTION: 0x00811BE0
void ModelAnimationTree::Entry::Advance(double dt, unsigned int flags)
{
 if (rate != 0.0f) {
  int step = (int)((double)rate * dt);
  int v = (int)(unsigned short)step + (int)playhead;
  unsigned char nf = (unsigned char)~flags;
  if (nf & 1) {
   v = (v + 0x10000) % 0x10000;
  } else {
   v &= (v <= 0) - 1;
   if (v >= 0xffff) v = 0xffff;
  }
  playhead = (unsigned short)v;
 }
}

// From src/Animation/0x00811C70_Animation_ModelAnimationTree_Entry_RetireIfFinished.cpp
// FUNCTION: 0x00811C70
void ModelAnimationTree::Entry::RetireIfFinished(void* model, unsigned int flags)
{
	if (alive) {
		float zero = 0.0f;
		int keep = ((flags & 1) == 0) || playhead != 0xffff || tween.unk4 > zero;
		unsigned char keepByte = (unsigned char)keep;
		*(unsigned char*)&alive = keepByte;
		if (!keepByte) {
			tween.SetImmediate(0.0f);
			unk24 = -1.0f;
			((GraphicsStructures::Object*)model)->ReleaseTrackRow(clipId);
			clipId = 0xffff;
		}
	}
}

// From src/Animation/0x00813670_Animation_ModelAnimationTree_Entry_SetTime.cpp
// FUNCTION: 0x00813670
void ModelAnimationTree::Entry::SetTime(float* seconds)
{
	double t = (double)*seconds * 65535.0;
	double r = t / (double)GetClipLength();
	playhead = (unsigned short)(int)r;
}

// From src/Animation/0x008136C0_Animation_ModelAnimationTree_Entry_SetPreviousTime.cpp
// FUNCTION: 0x008136C0
void ModelAnimationTree::Entry::SetPreviousTime(float* seconds)
{
	double t = (double)*seconds * 65535.0;
	double r = t / (double)GetClipLength();
	previousTime = (unsigned short)(int)r;
}
