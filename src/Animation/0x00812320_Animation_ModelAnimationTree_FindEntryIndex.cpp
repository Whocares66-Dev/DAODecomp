namespace Stub {
class Unused {
public:
	void* GetDword_0x0();
};
}

void __cdecl _invalid_parameter_noinfo();

namespace stdext {
template <class K, class V>
class hash_map {
public:
	void* find(void* out, const void* key);
};
}

namespace Animation {
class ModelAnimationTree {
public:
	int pad0[9];
	stdext::hash_map<const wchar_t*, int> nameMap;
	int FindEntryIndex(const void* nameKey);
};
}

using namespace Animation;

#pragma pack(push, 1)
struct FindResult {
	int node;
	int entry;
	bool found;
};
#pragma pack(pop)

struct FindOut {
	int a;
	int b;
	int c;
};

// FUNCTION: 0x00812320
int ModelAnimationTree::FindEntryIndex(const void* nameKey)
{
	FindOut out;
	FindResult r = *(FindResult*)nameMap.find(&out, &nameKey);
	if (r.found) {
		if (r.node == 0) {
			_invalid_parameter_noinfo();
		}
		if (r.entry == *(int*)(r.node + 4)) {
			_invalid_parameter_noinfo();
		}
		return *(int*)(r.entry + 0xc);
	}
	return -1;
}
