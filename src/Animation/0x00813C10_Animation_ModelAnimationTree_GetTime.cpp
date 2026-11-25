#include "Animation/ModelAnimationTree.h"
#include "ECBase/ECDynArray.h"
#include "VC8VectorAccess.h"

using namespace Animation;

// FUNCTION: 0x00813C10
float ModelAnimationTree::GetTime(void* name)
{
	float result = 0.0f;
	int idx = FindNode(name);
	if (idx != -1) {
		do {
			Entry* e = (unsigned)idx < entries.size() ? VC8VectorFirst(entries) + idx
			                                          : (Entry*)&ECBase::ECDynArray<Entry>::s_default;
			if (!e) break;
			float t = (float)e->GetPlayhead();
			float len = e->GetClipLength();
			result = (t / 65535.0) * len;
		} while (0);
	}
	return result;
}
