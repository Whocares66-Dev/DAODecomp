#include "GraphicsStructures/ExportValue.h"  // verified class header (tools/adopt.py)
void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    int unk1;
    class iterator {
    public:
        T* ptr;
        iterator(T* p) : ptr(p) {}
        iterator operator+(unsigned int n) const { iterator t = *this; t.ptr += n; return t; }
        T& operator*() const { return *ptr; }
    };
    iterator begin() { return iterator(first); }
    unsigned int size() const {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    void resize(unsigned int n);
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    T& operator[](unsigned int i) {
        if (i < this->size()) {
            if (!(i < this->size()))
                _invalid_parameter_noinfo();
            return *(this->first + i);
        }
        return s_default;
    }
};
}

namespace Core {
class Core {
public:
    template<class T> int VectorIndexOf(T* value);
};
}

struct Elem8 {
    int a;
    int b;
};

class TrackTree {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0A(); virtual void v0B();
    virtual void v0C(); virtual void v0D(); virtual void v0E(); virtual void v0F();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19();
    virtual void FillRow(void* entry, void* values, Elem8* row);
};

struct TrackEntry {
    char pad0[0x2c];
    short unk2C;
};

namespace GraphicsStructures {


class Object {
public:
    void AcquireTrackRow(TrackTree* tree, TrackEntry* entry);
private:
    int pad0[0x18c / 4];
    ECBase::ECDynArray<Elem8> rows;
    ECBase::ECDynArray<int> rowIndex;
    int pad1[(0x1d4 - 0x1ac) / 4];
    ECBase::ECDynArray<ExportValue> exportValues;
};
}

// FUNCTION: 0x0054D380
void GraphicsStructures::Object::AcquireTrackRow(TrackTree* tree, TrackEntry* entry)
{
    unsigned int count = exportValues.size();
    if (count != 0) {
        unsigned int key = 0;
        unsigned int idx = reinterpret_cast<Core::Core*>(&rowIndex)->VectorIndexOf<unsigned int>(&key);
        if (idx == (unsigned int)-1) {
            idx = rowIndex.size();
            rowIndex.resize(rowIndex.size() + 1);
            rows.resize(rows.size() + count);
        }
        rowIndex[idx] = 1;
        idx *= count;
        tree->FillRow(entry, &exportValues, &rows[idx]);
        entry->unk2C = (short)idx;
    }
}
