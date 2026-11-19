namespace std {
    template<class T> class vector {
    public:
        int proxy, first, last, end;
        vector(int a = 0);
        void _Tidy() throw();
        ~vector() { _Tidy(); }
        void push_back(T const& v);
    };
    class wstring {
    public:
        int pad[7];
        wstring();
        ~wstring();
    };
}

namespace Renderer {
    class SubmissionStage {
    public:
        int pad0[0x1f];
        SubmissionStage();
    };

    class SubmissionGroup {
    public:
        SubmissionGroup();
        void DeleteAll();
        std::vector<void*> unk0;
        std::vector<void*> unk10;
        std::wstring name;
        bool unk3c;
        SubmissionStage* AddClass();
        ~SubmissionGroup();
    };
}

// FUNCTION: 0x0046EE50
Renderer::SubmissionStage* Renderer::SubmissionGroup::AddClass()
{
    SubmissionStage* s = new SubmissionStage();
    unk0.push_back(s);
    return s;
}
