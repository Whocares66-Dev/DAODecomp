extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
class wstring {
public:
    char pad[0x1c];
    wstring(const char* s);
    ~wstring();
};
template<class T> class vector {
public:
    int pad0;
    T* first;
    T* last;
    T* cap;
    void resize(unsigned n);
    unsigned size() const { return first == 0 ? 0 : last-first; }
    T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
};
}
extern "C" void __cdecl _invalid_parameter_noinfo();
struct GFxValue {
    int tag, unk4;
    union { double num; const char* str; };
    double GetNumber() const { return num; }
    const char* GetString() const { return str; }
    int GetType() const { return tag; }
};
class MovieView {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34();
    virtual void vf38(const char*, int, int);
    virtual unsigned vf3C(const char*);
    virtual void vf40(int, const char*, unsigned, GFxValue*, unsigned);
    int unk4;
    void (__fastcall **cb)(void*, int);
    void Release() { cb[1](this,0); }
};
struct Ptr {
    MovieView* p;
    Ptr() : p(0) {}
    ~Ptr() { if (p) p->Release(); }
    MovieView* operator->() const { return p; }
};
class GuiMovie {
public:
    char pad0[0xc4];
    std::vector<GFxValue> vec_C4;
    Ptr GetMovieView();
    unsigned AddTokenObserverWithID(unsigned, std::wstring*, float);
    void ProcessAddTokenObserverBatch();
};
__forceinline GFxValue& ValueAt(std::vector<GFxValue>& values, const unsigned& i, GFxValue& fallback) {
    if (i < values.size()) return values[i];
    return fallback;
}
__forceinline GFxValue* ValueData(std::vector<GFxValue>& values) {
    if (values.size() > 0) {
    GFxValue* p = values.first;
    if (p > values.last) _invalid_parameter_noinfo();
    if (p >= values.last) _invalid_parameter_noinfo();
    return p;
    }
    return 0;
}
// FUNCTION: 0x0051A8B0
void GuiMovie::ProcessAddTokenObserverBatch() {
    static GFxValue s_defaultValue;
    unsigned count = GetMovieView()->vf3C("TokenManager.AddTokenObserverBatchData") / 3;
    if (count > 0) {
        vec_C4.resize(count*3);
        GetMovieView()->vf40(5,"TokenManager.AddTokenObserverBatchData",0,ValueData(vec_C4),vec_C4.size());
        for (unsigned i=0; i<count; ++i) {
            unsigned id = (unsigned)ValueAt(vec_C4,3*i,s_defaultValue).GetNumber();
            if (ValueAt(vec_C4,3*i+1,s_defaultValue).GetType() == 4) {
                std::wstring label(ValueAt(vec_C4,3*i+1,s_defaultValue).GetString());
                AddTokenObserverWithID(id,&label,(float)ValueAt(vec_C4,3*i+2,s_defaultValue).GetNumber());
            }
        }
        GetMovieView()->vf38("TokenManager.AddTokenObserverBatchData",0,1);
    }
}
