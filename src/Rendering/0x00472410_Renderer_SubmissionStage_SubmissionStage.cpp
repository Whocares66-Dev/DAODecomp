// Candidate for 0x00472410 Renderer::SubmissionStage::~SubmissionStage.

namespace std {
    template<class T>
    struct vector {
        void *first;
        void *last;
        void *end;
        int unk0C;
        void _Tidy() throw();
        ~vector() { _Tidy(); }
    };
    struct wstring {
        int unk[4];
        ~wstring();
    };
}

namespace Renderer {
    class SubmissionStage {
    public:
        std::vector<void*> items0;
        std::vector<void*> items10;
        std::vector<void*> items20;
        std::vector<void*> items30;
        std::vector<void*> items40;
        std::wstring name50;
        void DestroyContents();
        ~SubmissionStage();
    };
}

// FUNCTION: 0x00472410
Renderer::SubmissionStage::~SubmissionStage()
{
    DestroyContents();
}
