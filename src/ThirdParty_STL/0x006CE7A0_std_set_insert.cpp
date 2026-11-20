struct Tmp12 { int a; int b; int c; };
namespace std {
template<class T> class set;
template<> class set<int> {
public:
    void FUN_006CE260(void* out, const unsigned int* key);
    void insert(const int* key);
};
}
// FUNCTION: 0x006CE7A0 std::set<int>::insert
void std::set<int>::insert(const int* key)
{
    Tmp12 result;
    FUN_006CE260(&result, (const unsigned int*)key);
}
