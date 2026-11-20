namespace std {
template<class T> class ctype {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7(const char*, const char*, void*, int);
    void FUN_004E2070(const char*, const char*, void*);
};
}
// Forwards a range, destination, and range length to the virtual function.
// FUNCTION: 0x004E2070
void std::ctype<char>::FUN_004E2070(const char* first, const char* last, void* dest)
{
    f7(first, last, dest, last - first);
}
