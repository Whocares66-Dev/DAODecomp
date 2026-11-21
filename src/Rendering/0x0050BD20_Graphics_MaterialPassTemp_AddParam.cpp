// Candidate for 0x0050BD20 Graphics::MaterialPassTemp::AddParam.

namespace std {
template<class T> struct vector {
    int pad[4];
    __declspec(noalias) void push_back(const T& value);
    template<class U> void Add(U* const& v) { push_back((const T&)v); }
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    void RemoveAtSwap(unsigned int index);
};
}

void __cdecl _invalid_parameter_noinfo();
class Core {
public:
    int unk0;
    unsigned* begin;
    unsigned* end;
    template<class T> __declspec(noinline) int VectorIndexOf(const T& value);
};
template<class T> __declspec(noinline) int Core::VectorIndexOf(const T& value)
{
    unsigned* last = end;
    if (begin > last) _invalid_parameter_noinfo();
    unsigned* it = begin;
    if (it > end) _invalid_parameter_noinfo();
    while (it != last) {
        if (*it == value) break;
        ++it;
    }
    last = end;
    if (begin > last) _invalid_parameter_noinfo();
    if (!this) _invalid_parameter_noinfo();
    if (it == last) return -1;
    unsigned* first = begin;
    if (first > end) _invalid_parameter_noinfo();
    if (!this) _invalid_parameter_noinfo();
    return it - first;
}

template<class K, class V> class Map;
typedef Map<unsigned, unsigned> ParamMap;

struct TreeIter {
    ParamMap* tree;
    void* node;
    bool valid;
};

namespace Graphics {
class MaterialArtParameter {
public:
    virtual ~MaterialArtParameter();
    int unk4;
    unsigned nameId;
};
}
struct Ins {
    unsigned key;
    Graphics::MaterialArtParameter* value;
};

namespace std {
template<class K, class V> class map {
public:
    void insert(TreeIter* out, Ins* in);
    void erase(TreeIter* hint, ParamMap* tree, void* node);
};
}
template<class K, class V> class Map : public std::map<K,V> {
public:
    int pad0[5];
    void TryFind(TreeIter* out, unsigned* key);
    void* ValueOrDefault(const TreeIter& found) const;


    void Find(TreeIter* it, unsigned key) { TryFind(it, &key); }
};

namespace Graphics {
class MaterialPassTemp {
public:
    int pad0[0x25];                 // 0x00..0x93
    std::vector<unsigned int> unk94; // 0x94
    int pad1[12];                   // 0xA4..0xD3
    ParamMap unkD4;                      // 0xD4
    void AddParam(Graphics::MaterialArtParameter* parameter, bool fromSet);
};
}

// FUNCTION: 0x0050BD20
void Graphics::MaterialPassTemp::AddParam(Graphics::MaterialArtParameter* parameter, bool fromSet)
{
    if (parameter != 0) {
        if (fromSet) {
            TreeIter found;
            unkD4.Find(&found, parameter->nameId);
            Ins* ins = (Ins*)&found;
            ins->key = parameter->nameId;
            ins->value = parameter;
            TreeIter out;
            unkD4.insert(&out, ins);
        } else {
            TreeIter found;
            unkD4.Find(&found, parameter->nameId);
            if (found.valid) {
                Graphics::MaterialArtParameter* obj = *(Graphics::MaterialArtParameter**)unkD4.ValueOrDefault(found);
                unsigned index = ((Core*)&unk94)->VectorIndexOf((const unsigned&)obj);
                ((ECBase::ECDynArray<void*>*)&unk94)->RemoveAtSwap(index);
                unkD4.erase(&found, found.tree, found.node);
                if (obj != 0) {
                    delete obj;
                }
            }
        }
        unk94.push_back((const unsigned&)parameter);
    }
}
