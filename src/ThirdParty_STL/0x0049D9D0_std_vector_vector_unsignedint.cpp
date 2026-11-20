namespace std {
template<class T> struct vector {
    int unk0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    vector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void resize(unsigned int n, T v);
};
}
struct Offer { Offer(); Offer(const Offer&); ~Offer(); int pad[0x5d]; };
class vector : public std::vector<Offer> { public: vector(unsigned int n); };
// FUNCTION: 0x0049D9D0
vector::vector(unsigned int n) { if (n > 0) resize(n, Offer()); }
