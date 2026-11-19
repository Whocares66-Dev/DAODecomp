namespace std {
template <class T>
struct vector {
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    int _Pad;
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace ECBase {
class ECDynArray {
public:
    void* operator=(const std::vector<void*>& other);
};
}

namespace GUI {
void ResetDynArray(int unused, void* array);
}

// FUNCTION: 0x00726B80
void GUI::ResetDynArray(int unused, void* array)
{
    ((ECBase::ECDynArray*)array)->operator=(std::vector<void*>(0));
}
