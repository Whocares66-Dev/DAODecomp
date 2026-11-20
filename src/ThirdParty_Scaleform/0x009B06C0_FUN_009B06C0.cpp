#include <string.h>

template<class T>
class GArrayDataBase {
public:
    T* data;
    unsigned int size;
    void Resize(unsigned int newSize);
    void Insert(unsigned int index, const T* value);
};

// FUNCTION: 0x009B06C0
template<>
void GArrayDataBase<int>::Insert(unsigned int index, const int* value)
{
    Resize(size + 1);
    if (index < size - 1) {
        memmove(data + index + 1, data + index, (size - index) * sizeof(int) - sizeof(int));
    }
    int* p = data + index;
    if (p != 0)
        *p = *value;
}

