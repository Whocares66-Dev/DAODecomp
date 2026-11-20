void __cdecl _invalid_parameter_noinfo();
namespace std { template<class K,class V> struct map { int unk0; unsigned int unk4; int find(void* out, K key); bool FUN_004DF700(K key); }; }
template<class K,class V> bool std::map<K,V>::FUN_004DF700(K key);
template<> bool std::map<unsigned int,int>::FUN_004DF700(unsigned int key);
// FUNCTION: 0x004DF700
bool std::map<unsigned int,int>::FUN_004DF700(unsigned int key) {
    unsigned int value = unk4;
    int local[2];
    int* it = (int*)find(local, key);
    if (it[0] == 0 || it[0] != (int)this) _invalid_parameter_noinfo();
    return (unsigned int)it[1] != value;
}
