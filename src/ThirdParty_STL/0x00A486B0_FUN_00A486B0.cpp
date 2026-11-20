namespace ECMemory { void __cdecl operator_delete(void*); }
namespace Pathfinding { class AreaGridEntry { public: ~AreaGridEntry(); }; }
void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class K, class V> class map {
public:
    int pad0;
    int begin;
    void* find(void*, K*);
    void erase(int*, int, int);
    void FUN_00A486B0(int*);
};
}
// Deletes the entry for a key and erases it from the map.
// FUNCTION: 0x00A486B0
void std::map<int, void*>::FUN_00A486B0(int* key)
{
    int local[2];
    int* r = (int*)find(local, key);
    int head = r[0];
    int node = r[1];
    int endNode = this->begin;
    if (head == 0 || head != (int)this) _invalid_parameter_noinfo();
    if (node != endNode) {
        if (head == 0) _invalid_parameter_noinfo();
        if (node == ((std::map<int, void*>*)head)->begin) _invalid_parameter_noinfo();
        Pathfinding::AreaGridEntry* entry = (Pathfinding::AreaGridEntry*)((int*)node)[4];
        if (entry != 0) {
            delete entry;
        }
        erase(local, head, node);
    }
}
