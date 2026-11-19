namespace Animation {
class ModelAnimationTree {
public:
	class Entry {
	public:
		float GetClipLength();
		int pad0[11];
		short pad1;
		unsigned short playhead;
		void SetTime(float* seconds);
	};
};
}

using namespace Animation;

// FUNCTION: 0x00813670
void ModelAnimationTree::Entry::SetTime(float* seconds)
{
	double t = (double)*seconds * 65535.0;
	double r = t / (double)GetClipLength();
	playhead = (unsigned short)(int)r;
}
