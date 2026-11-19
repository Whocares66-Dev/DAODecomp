class ScriptVariable;

void operator delete(void*);

namespace std {
template<class T> class vector {
public:
    vector();
    void _Tidy() throw() {
        if (first) {
            ::operator delete(first);
        }
        first = 0;
        last = 0;
        end = 0;
    }
    ~vector() { _Tidy(); }
    int alloc;
    T* first;
    T* last;
    T* end;
};
}

class ScriptVariableTable {
public:
    ScriptVariableTable();
    std::vector<void*> byType[13];
    int unkD0;
};

// FUNCTION: 0x00703D80
ScriptVariableTable::ScriptVariableTable()
{
    unkD0 = 0;
}
