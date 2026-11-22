namespace ECMemory {
void operator_delete(void*) throw();
}

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T>
class vector {
public:
    int hdr;
    T* first;
    T* last;
    T* end;

    vector() : first(0), last(0), end(0) {}
    ~vector() {
        if (first)
            ECMemory::operator_delete(first);
        first = 0;
        last = 0;
        end = 0;
    }

    unsigned size();
    void push_back(const T&);
    void resize(unsigned, T);

    T& operator[](unsigned i) {
        if (!(i < (first == 0 ? 0 : (unsigned)(last - first))))
            _invalid_parameter_noinfo();
        return first[i];
    }

    class const_iterator {
    public:
        const vector* owner;
        T* ptr;

        const_iterator(T* p, const vector* v) : owner(0) {
            if (!(v && v->first <= p && p <= v->last))
                _invalid_parameter_noinfo();
            owner = v;
            ptr = p;
        }

        const_iterator& operator+=(int n) {
            if (!owner)
                _invalid_parameter_noinfo();
            if (!(ptr + n <= owner->last && ptr + n >= owner->first))
                _invalid_parameter_noinfo();
            ptr += n;
            return *this;
        }

        const T& operator*() const {
            if (!owner)
                _invalid_parameter_noinfo();
            if (!(ptr < owner->last))
                _invalid_parameter_noinfo();
            return *ptr;
        }
    };

    class iterator : public const_iterator {
    public:
        iterator(T* p, const vector* v) : const_iterator(p, v) {}
        iterator& operator+=(int n) {
            const_iterator::operator+=(n);
            return *this;
        }
        iterator& operator-=(int n) { return *this += -n; }
        iterator operator-(int n) const {
            iterator tmp = *this;
            return tmp -= n;
        }
        T& operator*() const { return const_cast<T&>(const_iterator::operator*()); }
    };

    iterator end_it() { return iterator(last, this); }
    T& back() { return *(end_it() - 1); }
    void pop_back() {
        if (!empty())
            --last;
    }
    bool empty() const { return (first == 0 ? 0 : (unsigned)(last - first)) == 0; }
};
}

namespace Pathfinding {
struct Entry;
struct EdgeRef {
    unsigned short block;
    unsigned short entrance;
};
typedef std::vector<Entry> EntryVec;

class MapAbstraction {
public:
    void Neighbours(unsigned, unsigned, std::vector<EdgeRef>*);
};

class MapAbstractionBuilder {
public:
    int pad0[12];
    int blocksX;
    int ParentBlock(int);
    int ParentEntrance(void*, void*, unsigned, int);
    void SetParentEntrance(const EntryVec&, void*, unsigned, int, int, int);
    void EncodeSuperLevel(void*, std::vector<int>*, EntryVec*, std::vector<unsigned char>*);
    void BuildSuperLevel(MapAbstraction*, EntryVec*, std::vector<unsigned char>*, std::vector<EdgeRef>*);
};
}

template<class T>
__declspec(noinline) unsigned std::vector<T>::size() {
    return first == 0 ? 0 : (unsigned)(last - first);
}

using namespace Pathfinding;

__declspec(noinline) int MapAbstractionBuilder::ParentBlock(int block) {
    int col = block % blocksX;
    int row = block / blocksX;
    return col / 2 + ((blocksX + 1) / 2) * (row / 2);
}

// FUNCTION: 0x00A50FC0
void MapAbstractionBuilder::BuildSuperLevel(MapAbstraction* abstraction, EntryVec* table,
                                            std::vector<unsigned char>* bytes,
                                            std::vector<EdgeRef>* entrances)
{
    std::vector<int> counts;
    std::vector<EdgeRef> pending;
    std::vector<EdgeRef> component;
    for (unsigned i = 0; i < entrances->size(); ++i) {
        EdgeRef seed;
        seed.block = (*entrances)[i].block;
        seed.entrance = (*entrances)[i].entrance;
        pending.push_back(seed);

        while (!pending.empty()) {
            int parent = ParentEntrance(table, bytes, pending.back().block, pending.back().entrance);
            unsigned block = ParentBlock(pending.back().block);
            if (parent != 255) {
                pending.pop_back();
                continue;
            }

            if ((int)block >= (counts.first == 0 ? 0 : counts.last - counts.first))
                counts.resize(block + 1, 0);
            ++counts[block];
            component.push_back(pending.back());
            pending.pop_back();

            while (!component.empty()) {
                std::vector<EdgeRef> neighbours;
                SetParentEntrance(*table, bytes, component.back().block, component.back().entrance,
                                  block, counts[block] - 1);
                abstraction->Neighbours(component.back().block, component.back().entrance, &neighbours);
                component.pop_back();
                for (unsigned j = 0; j < neighbours.size(); ++j) {
                    if (ParentEntrance(table, bytes, neighbours[j].block, neighbours[j].entrance) != 255)
                        continue;
                    if ((unsigned)ParentBlock(neighbours[j].block) == block)
                        component.push_back(neighbours[j]);
                    else
                        pending.push_back(neighbours[j]);
                }
            }
        }
    }
    EncodeSuperLevel(abstraction, &counts, table, bytes);
}

