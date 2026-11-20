// Candidate for 0x00A3AEF0 CombatAnimTable::ReadRowColumns.

class GdaTable {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual int GetRowCount();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual bool GetCell(unsigned int row, unsigned int column, unsigned int* value);
};

namespace ECBase {
    template<class T> class ECDynArray {
    public:
        static T s_default;
    };
}

void __cdecl _invalid_parameter_noinfo();

namespace std {
    template<class T> class vector {
    public:
        int proxy;
        T* first;
        T* last;
        T* end;
        unsigned int size();
        __forceinline unsigned int inlineSize() const { return first == 0 ? 0 : (unsigned int)(last - first); }
        __forceinline unsigned int capacity() const { return first == 0 ? 0 : (unsigned int)(end - first); }
        static __forceinline T* fillOne(T* p, const T& value) {
            *p = value;
            return p + 1;
        }
        __forceinline void push_back(const T& value) {
            if (inlineSize() < capacity()) {
                last = fillOne(last, value);
            } else {
                T* where = last;
                if (first > where) _invalid_parameter_noinfo();
                int iter[2];
                insert(iter, this, where, &value);
            }
        }
        __forceinline T& at(unsigned int i) {
            if (i < inlineSize()) {
                if (!(i < inlineSize())) _invalid_parameter_noinfo();
                return first[i];
            }
            return (T&)ECBase::ECDynArray<int>::s_default;
        }
        void insert(void* outIter, void* whereContainer, void* wherePtr, const void* value);
    };
}

void __cdecl _invalid_parameter_noinfo();

class CombatAnimTable {
public:
    static bool __stdcall ReadRowColumns(unsigned int row, std::vector<unsigned int>& columnIds, std::vector<unsigned int>& outValues, GdaTable* gdaTable);
};

// FUNCTION: 0x00A3AEF0
bool __stdcall CombatAnimTable::ReadRowColumns(unsigned int row, std::vector<unsigned int>& columnIds, std::vector<unsigned int>& outValues, GdaTable* gdaTable)
{
    std::vector<unsigned int>* ids = &columnIds;
    bool ok = true;
    for (unsigned int i = 0; i < ids->size(); ++i) {
        std::vector<unsigned int>* out = &outValues;
        {
            unsigned int value = 0;
            unsigned int column = ids->at(i);
            ok &= ((GdaTable* volatile&)gdaTable)->GetCell(row, column, &value);
            out->push_back(value);
        }
    }
    return ok;
}


