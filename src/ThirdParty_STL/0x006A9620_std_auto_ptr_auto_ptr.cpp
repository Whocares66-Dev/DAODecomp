namespace ECMemory { void operator_delete(void* p); }
namespace std {
class wstring { public: ~wstring(); };
template<class T> class auto_ptr {
public:
    T* _Myptr;
    ~auto_ptr() {
        T* p = _Myptr;
        if (p != 0) {
            p->~T();
            ECMemory::operator_delete(p);
        }
    }
};
}
template class std::auto_ptr<std::wstring>;

// FUNCTION: 0x006A9620 std::auto_ptr<std::wstring>::~auto_ptr
