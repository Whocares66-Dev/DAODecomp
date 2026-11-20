template<class T> struct GArrayDataBase {
    T* data; unsigned size; unsigned capacity;
    __forceinline GArrayDataBase() : data(0), size(0), capacity(0) {}
    void Resize(unsigned newSize);
};

struct Count { unsigned value; };
void __fastcall FUN_009E33E0(void*, Count);
class FUN_009EC480 {
public:
    FUN_009EC480* array;

    GArrayDataBase<int> storage;
    FUN_009EC480(FUN_009EC480* value, unsigned count);
};
// Initializes the array and fills its entries with -1.
// FUNCTION: 0x009EC480
FUN_009EC480::FUN_009EC480(FUN_009EC480* value, unsigned count) : array(value) {
    Count c = { count };
    FUN_009E33E0(array, c);
    storage.Resize(count);
    for (unsigned i = 0; i < storage.size; ++i)
        storage.data[i] = -1;
}



