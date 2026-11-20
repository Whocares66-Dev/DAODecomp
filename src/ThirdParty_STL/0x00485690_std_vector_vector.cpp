struct Guard { Guard() {} ~Guard(); };
struct OnlineRec84 { int d[21]; };
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* _Myend;
    Guard guard;
    vector(unsigned int count);
    void resize(unsigned int count);
};
template<class T> vector<T>::vector(unsigned int count)
    : first(0), last(0), _Myend(0)
{
    if (count > 0) resize(count);
}
template class vector<OnlineRec84>;
}
// FUNCTION: 0x00485690 std::vector<OnlineRec84>::vector
