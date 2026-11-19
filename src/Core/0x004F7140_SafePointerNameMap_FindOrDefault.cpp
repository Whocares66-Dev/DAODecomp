// Candidate for 0x004F7140 SafePointerNameMap::FindOrDefault.

namespace std {
template<class K, class V>
struct map {
    V* find(void* out, const void* key);
};
}

void __cdecl _invalid_parameter_noinfo();

class SafePointerNameMap {
public:
    struct Node {
        SafePointerNameMap* owner;
        int index;
    };
    int unk0;
    int count;
    void* FindOrDefault(void* name);
};

// FUNCTION: 0x004F7140
void* SafePointerNameMap::FindOrDefault(void* name) {
    struct Key { int a; int b; } key;
    Node* n = (Node*)((std::map<int, int>*)this)->find(&key, name);
    SafePointerNameMap* owner = n->owner;
    int idx = n->index;
    int cnt = this->count;
    if (owner == 0 || owner != this) {
        _invalid_parameter_noinfo();
    }
    if (idx != cnt) {
        if (owner == 0) {
            _invalid_parameter_noinfo();
        }
        if (idx == owner->count) {
            _invalid_parameter_noinfo();
        }
        return (char*)0 + idx + 0x28;
    }
    return (char*)this + 0x28;
}
