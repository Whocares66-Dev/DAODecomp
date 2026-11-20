#include <string.h>
void __cdecl operator_delete(void* p);
class TiXmlString {
public:
    struct Rep { unsigned size; unsigned capacity; char str[1]; };
    Rep* rep_;
    static Rep nullrep_;
    TiXmlString() : rep_(&nullrep_) {}
    ~TiXmlString() { if (rep_ != &nullrep_) operator_delete(rep_); }
    unsigned length() const { return rep_->size; }
    unsigned capacity() const { return rep_->capacity; }
    char* data() const { return rep_->str; }
    void init(unsigned, unsigned);
    void swap(TiXmlString& other) { Rep* p = rep_; rep_ = other.rep_; other.rep_ = p; }
    void reserve(unsigned cap);
};
__declspec(noinline) void TiXmlString::init(unsigned sz, unsigned cap) {
    if (cap) {
        rep_ = (Rep*)new int[(cap + 15) >> 2];
        rep_->size = sz;
        rep_->str[sz] = 0;
        rep_->capacity = cap;
    } else rep_ = &nullrep_;
}
// Reserves space for the string while preserving its contents.
// FUNCTION: 0x004B5140
void TiXmlString::reserve(unsigned cap) {
    if (cap > capacity()) {
        TiXmlString tmp;
        tmp.init(length(), cap);
        memcpy(tmp.data(), data(), length());
        swap(tmp);
    }
}

