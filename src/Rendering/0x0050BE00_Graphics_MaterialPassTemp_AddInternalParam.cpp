namespace std {
template<class T>
struct vector {
    __declspec(noalias) void push_back(const T& v);
    int pad[4];
};
}

struct TreeIter {
    void* node;
    void* extra;
};

struct FindResult {
    TreeIter it;
    bool found;
};

namespace Graphics {
class MaterialParam {
public:
    virtual ~MaterialParam();
    unsigned int nameId;
    __forceinline unsigned int GetID() const { return nameId; }
};
}
typedef Graphics::MaterialParam Param;

struct ParamPair {
    unsigned int key;
    Param* value;
};

struct InsertResult {
    TreeIter it;
    bool inserted;
};

namespace std {
template<class K, class V> struct map {
    TreeIter* erase(TreeIter* out,TreeIter where);
    InsertResult* insert(InsertResult* out,const ParamPair& entry);
    int pad[4];
};
}
template<class K, class V> class Map : public std::map<K,V> {
public:
    FindResult* TryFind(FindResult* out,const unsigned int& key);
    Param** ValueOrDefault(const FindResult& found) const;
    V defaultValue;
};

namespace ECBase {
template<class T>
struct ECDynArray {
    void RemoveAtSwap(unsigned int index);
};
}

class Core {
public:
    int unk0;
    void* begin;
    void* end;
    void* capacity;
    template<class T> unsigned int VectorIndexOf(const T& value);
};
void __cdecl _invalid_parameter_noinfo();
template<class T>
__declspec(noinline) unsigned int Core::VectorIndexOf(const T& value)
{
    T* last = (T*)end;
    if (last < (T*)begin) _invalid_parameter_noinfo();
    T* first = (T*)begin;
    if ((T*)end < first) _invalid_parameter_noinfo();
    T* current = first;
    while (current != last) {
        if (*current == value) break;
        ++current;
    }
    last = (T*)end;
    if (last < (T*)begin) _invalid_parameter_noinfo();
    if (this == 0) _invalid_parameter_noinfo();
    if (current == last) return -1;
    first = (T*)begin;
    if ((T*)end < first) _invalid_parameter_noinfo();
    if (this == 0) _invalid_parameter_noinfo();
    return current - first;
}

namespace Graphics {
class MaterialPassTemp {
public:
    int pad0[0xa4 / 4];
    std::vector<Param*> unkA4;
    int pad1[0x20 / 4];
    Map<unsigned int, Param*> unkD4;
    void AddInternalParam(Param* parameter, bool fromSet);
};
}

// FUNCTION: 0x0050BE00
void Graphics::MaterialPassTemp::AddInternalParam(Param* parameter, bool fromSet)
{
    struct { union { FindResult find; ParamPair entry; TreeIter erased; }; InsertResult inserted; } work;
    if (parameter != 0) {
        if (fromSet) {
            unkD4.TryFind(&work.find,parameter->GetID());
            work.entry.key = parameter->nameId;
            work.entry.value = parameter;
            unkD4.insert(&work.inserted,work.entry);
        } else {
            unkD4.TryFind(&work.find,parameter->GetID());
            if (work.find.found) {
                Param* value = *unkD4.ValueOrDefault(work.find);
                unsigned int idx = ((Core*)&unkA4)->VectorIndexOf(value);
                ((ECBase::ECDynArray<void*>*)&unkA4)->RemoveAtSwap(idx);
                unkD4.erase(&work.erased,work.find.it);
                if (value != 0) {
                    delete value;
                }
            }
        }
        unkA4.push_back(parameter);
    }
}
