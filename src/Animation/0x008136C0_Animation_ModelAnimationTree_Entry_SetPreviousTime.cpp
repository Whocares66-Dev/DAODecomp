namespace Animation {
class ModelAnimationTree {
public:
	class Entry {
	public:
		float GetClipLength();
		int pad0[12];
		unsigned short previousTime;
		void SetPreviousTime(float* seconds);
	};
};
}

using namespace Animation;

// FUNCTION: 0x008136C0
void ModelAnimationTree::Entry::SetPreviousTime(float* seconds)
{
	double t = (double)*seconds * 65535.0;
	double r = t / (double)GetClipLength();
	previousTime = (unsigned short)(int)r;
}
