void __cdecl _invalid_parameter_noinfo();
namespace std {
    template<class T> class vector {
    public:
        int proxy; T* first; T* last; T* end;
        unsigned size() const { return first == 0 ? 0 : last-first; }
        bool empty() const { return size() == 0; }
        T& front() { T* p = first; if (!(first <= p && p <= last)) _invalid_parameter_noinfo(); if (!(p < last)) _invalid_parameter_noinfo(); return *p; }
        vector(int a = 0);
        void _Tidy() throw();
        ~vector() { _Tidy(); }
    };
    class wstring {
    public:
        int proxy;
        int bx[4];
        unsigned size;
        unsigned res;
        wstring();
        ~wstring();
        const wchar_t* c_str() const {
            return res >= 8 ? *(const wchar_t**)&bx[0] : (const wchar_t*)&bx[0];
        }
    };
}

class IRoomLayout {
public:
    std::wstring& GetName();
};

void __cdecl _invalid_parameter_noinfo();
int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

namespace Renderer {
    class SubmissionGroup {
    public:
        void* FindClass(const wchar_t* name);
        std::vector<void*> unk0;
        std::vector<void*> unk10;
        std::wstring name;
        bool unk3c;
    };
}

// FUNCTION: 0x0046EB10
void* Renderer::SubmissionGroup::FindClass(const wchar_t* name)
{
    unsigned count = unk0.size();
    void** __restrict base; if (!unk0.empty()) base = &unk0.front(); else base = 0;
    for (unsigned i = 0; i < count; ++i) {
        IRoomLayout* layout = (IRoomLayout*)base[i];
        if (_wcsicmp(name, layout->GetName().c_str()) == 0) return base[i];
    }
    return 0;
}


