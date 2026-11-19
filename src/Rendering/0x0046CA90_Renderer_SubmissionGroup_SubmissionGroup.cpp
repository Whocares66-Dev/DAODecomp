namespace std {
    template<class T> class vector {
    public:
        int proxy, first, last, end;
        vector(int a = 0);
        void _Tidy() throw();
        ~vector() { _Tidy(); }
    };
    class wstring {
    public:
        int pad[7];
        wstring();
        ~wstring();
    };
}

namespace Renderer {
    class SubmissionGroup {
    public:
        SubmissionGroup();
        void DeleteAll();
        std::vector<void*> unk0;
        std::vector<void*> unk10;
        std::wstring name;
        bool unk3c;
        ~SubmissionGroup();
    };
}

// FUNCTION: 0x0046CA90
Renderer::SubmissionGroup::SubmissionGroup()
{
    unk3c = true;
}
