void __cdecl _invalid_parameter_noinfo();

namespace std {
class wstring {
public:
    int pad[7];
};
template<class T> class vector {
public:
    static T s_default;
};
template<class T> class list {
public:
    void remove(const T* value);
};
}

class Core {
public:
    int pad0[2];
    int unk8;
    template<class T> __declspec(noalias) void ListRemoveValue(T* value);
};


namespace stdext {
template<class K, class V> class hash_map {
public:
    struct PairResult {
        void* node;
        void* value;
        bool found;
    };
    __declspec(noalias) PairResult find_pair(const K* key);
private:
    int pad[10];
};
}

namespace ECResMan {
struct Source {
    int pad0[0x54 / 4];
    std::wstring* begin;
    std::wstring* end;
    char pad1[0x69 - 0x5c];
    char flag;
};

class ResMan {
public:
    void UnindexSourceByType(Source* source);
private:
    int pad0[5];
    stdext::hash_map<std::wstring, int> typeMap;
};
}

// Stand-in body, as in matched ReleaseSourceRef (0x004C7A10): expose that
// ListRemoveValue reads the value without retaining or modifying its address.
// The actual callee is separately matched at 0x00745230.
template<class T> __declspec(noinline) void Core::ListRemoveValue(T* value) { unk8 = *value; }

// FUNCTION: 0x004C6330
void ECResMan::ResMan::UnindexSourceByType(Source* source) {
    if (source != 0 && source->flag != 0) {
        unsigned count;
        if (source->begin == 0) {
            count = 0;
        } else {
            count = (source->end - source->begin);
        }
        for (unsigned i = 0; i < count; ++i) {
            const std::wstring* name = i < (source->begin ? (unsigned)(source->end - source->begin) : 0) ? source->begin + i : &std::vector<std::wstring>::s_default;
            stdext::hash_map<std::wstring, int>::PairResult r = typeMap.find_pair(name);
            if (r.found) {
                void* const node = r.node;
                if (node == 0) {
                    _invalid_parameter_noinfo();
                }
                if (r.value == *(void**)((char*)node + 4)) {
                    _invalid_parameter_noinfo();
                }
                ((Core*)*(void**)((char*)r.value + 0x24))->ListRemoveValue((unsigned*)&source);
            }
        }
    }
}
