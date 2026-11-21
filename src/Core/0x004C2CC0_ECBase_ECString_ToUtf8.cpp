#include <windows.h>
#include <string.h>

void* operator_new(unsigned int size);
void operator_delete(void* p) throw();

namespace std {
class string {
public:
    int unk0;
    char buf4[16];
    unsigned size14;
    unsigned cap18;
    string() {
        cap18 = 0xf;
        size14 = 0;
        buf4[0] = 0;
    }
    string(const char* p) { cap18 = 15; size14 = 0; buf4[0] = 0; assign(p, strlen(p)); }
    ~string() throw() {
        if (cap18 >= 16)
            operator_delete(*(void**)buf4);
    }
    void erase(unsigned p, unsigned n);
    void assign(const char* p, unsigned n);
    void assign(const char* p);
    const char* c_str() const { return cap18 >= 16 ? *(const char**)buf4 : buf4; }
};
}

namespace ECBase {
class ECString {
public:
    int unk0;
    void* data4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    unsigned capacity18;
    std::string ToUtf8();
};
}

// FUNCTION: 0x004C2CC0
std::string ECBase::ECString::ToUtf8()
{
    int size = 0;
    std::string tmp;
    tmp.erase(0, 0xffffffffu);
    const wchar_t* s = capacity18 >= 8 ? *(const wchar_t**)&data4 : (const wchar_t*)&data4;
    if (s[0] != 0) {
        size = unk14;
        if (size > 0) {
            int len = WideCharToMultiByte(0xfde9, 0, capacity18 >= 8 ? *(const wchar_t**)&data4 : (const wchar_t*)&data4, size, NULL, 0, NULL, NULL);
            if (len > 0) {
                char* buf = (char*)operator_new(len + 1);
                if (buf != 0) {
                    memset(buf, 0, len + 1);
                    s = capacity18 >= 8 ? *(const wchar_t**)&data4 : (const wchar_t*)&data4;
                    len = WideCharToMultiByte(0xfde9, 0, s, size, buf, len, NULL, NULL);
                    if (len > 0)
                        tmp.assign(buf);
                    operator_delete(buf);
                }
            }
        }
    }
    return std::string(tmp.c_str());
}


