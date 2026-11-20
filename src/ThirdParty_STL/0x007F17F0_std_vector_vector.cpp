struct Guard { Guard() {} ~Guard(); };
namespace Conversation { struct Participant { unsigned a; bool b; bool c; int d; float e; unsigned f; Participant() : a(-1), b(false), c(false), d(-1), e(0.0f), f(-1) {} }; }
namespace std {
template<class T> class vector {
public:
    int unk0; T* first; T* last; T* end; Guard guard;
    vector(unsigned int n);
    void resize(unsigned int n);
};
template<class T> vector<T>::vector(unsigned int n) : first(0), last(0), end(0) { if (n > 0) resize(n); }
}
// FUNCTION: 0x007F17F0 std::vector<Conversation::Participant>::vector
template std::vector<Conversation::Participant>::vector(unsigned int);
