namespace GMemory { void* __stdcall Alloc(unsigned int size); }
template<class T> class GArrayDataBase {
public:
    T* data;
    unsigned int count;
    void Resize(unsigned int newSize);
};
class GArrayDataBase_Outer {
public:
    int* first;
    void* second;
    int* third;
    int fourth;
    GArrayDataBase<int*> array;
    int pad18[1];
    int* freeList;
    void FUN_00981420();
};
// Returns a recycled element, or allocates and appends a new element.
// FUNCTION: 0x00981420
void GArrayDataBase_Outer::FUN_00981420() {
    int* item = freeList;
    if (item != 0) {
        freeList = (int*)item[0x20];
    } else {
        item = (int*)GMemory::Alloc(0x84);
    }
    if (item != 0) {
        GArrayDataBase<int*>* a = &array;
        unsigned int newSize = a->count;
        ++newSize;
        a->Resize(newSize);
        a->data[newSize - 1] = item;
        int* oldThird = third;
        second = item;
        fourth = (int)((char*)oldThird - 4);
        third = item + 0x20;
        first = item;
        return;
    }
    --first;
}







