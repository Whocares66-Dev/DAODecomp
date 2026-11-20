struct Guard { Guard() {} ~Guard(); };
namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    void resize(unsigned int n, T val);
    int _Alval;
    T* first;
    T* last;
    T* _Myend;
    Guard guard;
};
template<class T> vector<T>::vector(unsigned int count)
    : first(0), last(0), _Myend(0) {
    if (count > 0) resize(count, 0);
}
}
// FUNCTION: 0x00534AA0 std::vector<float>::vector
template class std::vector<float>;