// Candidate for 0x0046EED0 Renderer::SubmissionGroup::~SubmissionGroup. Check: python tools/daocheck.py <this file>

namespace std {
    template<class T> class vector {
    public:
        int proxy, first, last, end;
        void _Tidy() throw();
        ~vector() { _Tidy(); }
    };
    class wstring {
    public:
        ~wstring();
    };
}

namespace Renderer {
    class SubmissionGroup {
    public:
        void DeleteAll();
        std::vector<void*> unk0;
        std::vector<void*> items;
        std::wstring name;
        ~SubmissionGroup();
    };
}

// FUNCTION: 0x0046EED0
Renderer::SubmissionGroup::~SubmissionGroup()
{
    DeleteAll();
}
