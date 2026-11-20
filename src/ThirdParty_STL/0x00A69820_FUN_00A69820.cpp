namespace ECMemory {
void __cdecl Free(void* p);
}

class Object {
public:
    ~Object();
};

namespace std {
template<class K, class V> class map {
public:
    int pad0;
    int begin;
    void* find(void* outIterator, K* key);
    void erase(int* outIterator, int head, int node);
    void FUN_00A69820(K* key);
};
}

void __cdecl _invalid_parameter_noinfo();

// Erases the entry for a key from the map, destroying and freeing its value object.
// FUNCTION: 0x00A69820
void std::map<int, void*>::FUN_00A69820(int* key)
{
    int local[2];
    int* r = (int*)find(local, key);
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
        if (node == ((std::map<int, void*>*)head)->begin) {
            _invalid_parameter_noinfo();
        }
        Object* obj = (Object*)((int*)node)[10];
        if (obj != 0) {
            obj->~Object();
            ECMemory::Free(obj);
        }
        erase(local, head, node);
    }
}
