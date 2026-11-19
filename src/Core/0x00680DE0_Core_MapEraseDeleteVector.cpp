namespace ECMemory {
void __cdecl operator_delete(void* p);
}

namespace std {
template<class T> class vector {
public:
    void _Tidy() throw();
};
template<class K, class V> class map {
public:
    void* find(void* outIterator, K* key);
};
}

class Core {
public:
    int pad0[1];
    int begin;
    int end;
    void FUN_00680220(int* outIterator, int head, int node);
    void MapEraseDeleteVector(int* key);
};

void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x00680DE0
void Core::MapEraseDeleteVector(int* key)
{
    int local[2];
    int* r = (int*)((std::map<int, void*>*)this)->find(local, key);
    int head = r[0];
    int node = r[1];
    int endNode = this->begin;
    if (head == 0 || head != (int)this) {
        _invalid_parameter_noinfo();
    }
    if (node != endNode) {
        if (head == 0) {
            _invalid_parameter_noinfo();
        }
        if (node == ((Core*)head)->begin) {
            _invalid_parameter_noinfo();
        }
        std::vector<void*>* vec = (std::vector<void*>*)((int*)node)[4];
        if (vec != 0) {
            vec->_Tidy();
            ECMemory::operator_delete(vec);
        }
        this->FUN_00680220(local, head, node);
    }
}
