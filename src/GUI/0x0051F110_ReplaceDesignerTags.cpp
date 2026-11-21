#include <windows.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int unk0;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    } bx;
    unsigned size;
    unsigned res;
    wchar_t* c_str() { if (res >= 8) return bx.ptr; return bx.buf; }
    wchar_t& operator[](unsigned i) { if (i <= size) { wchar_t* p; if (res >= 8) p = bx.ptr; else p = bx.buf; return p[i]; } _ReadWriteBarrier(); unsigned n = size; wchar_t* p; if (res >= 8) p = bx.ptr; else p = bx.buf; return p[n]; }
    unsigned find(wchar_t ch, unsigned pos) const;
    wstring substr(unsigned pos, unsigned count);
    void replace(unsigned pos, unsigned count, const wstring& s);
};
}

namespace ECBase {
class ECString {
public:
    void ReplaceAll(ECString* from, ECString* to);
};
}

class C2DASource {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual int GetCount();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void GetStringByIndices(int index, int column, std::wstring* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

struct CRules {
    int unk0;
    GdaStore* gdaStore;
};
extern CRules* g_rules;

std::wstring ExpandDesignerTag(const std::wstring& tag);

// FUNCTION: 0x0051F110
void ReplaceDesignerTags(std::wstring* param_1)
{
    std::wstring* s = param_1;
    GdaStore* store = g_rules->gdaStore;
    C2DASource* table = store->FindTable(0x8f);
    if (table != 0) {
        std::wstring a;
        std::wstring b;
        int count = table->GetCount();
        for (int i = 0; i < count; ++i) {
            table->GetStringByIndices(i, 1, &a);
            table->GetStringByIndices(i, 2, &b);
            ((ECBase::ECString*)s)->ReplaceAll((ECBase::ECString*)&a, (ECBase::ECString*)&b);
        }
    }
    unsigned i = 0;
    if (i < s->size) {
        do {
            if ((*s)[i] == L'<') {
                unsigned j = s->find(0x3e, i);
                if (j == (unsigned)-1) break;
                std::wstring tag = s->substr(i, j - i + 1);
                s->replace(i, tag.size, ExpandDesignerTag(tag));
            }
            ++i;
        } while (i < s->size);
    }
}




