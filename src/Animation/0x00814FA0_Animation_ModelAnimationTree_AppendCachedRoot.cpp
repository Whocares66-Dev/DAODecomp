namespace Animation {
struct BlendTreeNode {
	int pad[8];
};
}

namespace std {
template<class T> struct vector {
	void push_back(const T& v);
	T* first;
	T* last;
	T* end;
};
}

namespace Animation {
class ModelAnimationTree {
public:
	int pad0[8];
	std::vector<BlendTreeNode> nodes;
	int pad1[6];
	float weight;
	bool AppendCachedRoot(std::vector<BlendTreeNode>* normalNodes);
};
}

// FUNCTION: 0x00814FA0
bool Animation::ModelAnimationTree::AppendCachedRoot(std::vector<BlendTreeNode>* normalNodes)
{
	if (weight > 0) {
		normalNodes->push_back(*reinterpret_cast<BlendTreeNode*>(&nodes));
		return true;
	}
	return false;
}
