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

class ScriptVarTable {
public:
    void * CreateVariable(void* name, unsigned char type);
};

class ScriptVariableTable {
public:
    ScriptVariableTable();
    void * FindVariable(const void* key, unsigned char variableType);
    void * FindOrCreateVariable(void* name, int type, int create);
    std::vector<void*> byType[13];
    int unkD0;
};

// FUNCTION: 0x00703BF0
void * ScriptVariableTable::FindOrCreateVariable(void* name, int type, int create)
{
    void* found = FindVariable(name, (unsigned char)type);
    if (found == 0 && (char)create != 0) {
        return reinterpret_cast<ScriptVarTable*>(this)->CreateVariable(name, (unsigned char)type);
    }
    return found;
}
