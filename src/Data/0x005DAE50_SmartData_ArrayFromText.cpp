namespace std {
template <class T>
class vector {
public:
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

namespace ECBase {
template <class T>
class ECDynArray {
public:
    void* operator=(std::vector<int>& other);
};
}

namespace SmartData {
// FUNCTION: 0x005DAE50
void ArrayFromText(void* unused, void* array)
{
    ((ECBase::ECDynArray<unsigned char>*)array)->operator=(std::vector<int>(0));
}
}
