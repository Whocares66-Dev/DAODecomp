// Candidate for 0x004B51E0 TiXmlString::assign.

void __cdecl Free(void* p);
void* __cdecl operator_new(unsigned int size);
void __cdecl operator_delete(void* p);
void* __cdecl memcpy(void* dst, const void* src, unsigned int count);
void* __cdecl memmove(void* dst, const void* src, unsigned int count);

class TiXmlString {
public:
    TiXmlString() : rep_(nullrep_) {}
    ~TiXmlString() {
        if (rep_ != nullrep_) {
            operator_delete(rep_);
        }
    }
    inline char* alloc(unsigned int sz, unsigned int cap) {
        unsigned int* p = (unsigned int*)nullrep_;
        if (cap != 0) {
            p = new unsigned int[(cap + 0xf) >> 2];
            p[0] = sz;
            ((char*)p)[sz + 8] = 0;
            p[1] = cap;
        }
        return (char*)p;
    }
    TiXmlString& assign(const char* str, unsigned int len);
    static char nullrep_[12];
    char* rep_;
};

// FUNCTION: 0x004B51E0
TiXmlString& TiXmlString::assign(const char* str, unsigned int len) {
    unsigned int cap = *(unsigned int*)(rep_ + 4);
    if (len > cap || cap > len * 3 + 0x18) {
        TiXmlString tmp;
        char* np = tmp.alloc(len, len);
        memcpy(np + 8, str, len);
        char* t = rep_;
        rep_ = np;
        tmp.rep_ = t;
    } else {
        memmove(rep_ + 8, str, len);
        *(unsigned int*)rep_ = len;
        rep_[len + 8] = 0;
    }
    return *this;
}
