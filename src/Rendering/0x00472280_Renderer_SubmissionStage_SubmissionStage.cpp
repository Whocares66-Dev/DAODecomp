// Candidate for 0x00472280 Renderer::SubmissionStage::SubmissionStage.

namespace std {
    template<class T>
    struct vector {
        int pad[4];
        vector(int alloc = 0);
        ~vector();
    };
    struct wstring {
        int pad[7];
        wstring();
        ~wstring();
    };
}

class RenderObject {
public:
    virtual void Release(bool deleteSelf);
};

namespace Renderer {
    class SubmissionStage {
    public:
        std::vector<unsigned int> items0;
        std::vector<unsigned int> items10;
        std::vector<unsigned int> items20;
        std::vector<unsigned int> items30;
        std::vector<unsigned int> items40;
        std::wstring name50;
        int unk6c;
        int unk70;
        RenderObject* unk74;
        int unk78;
        SubmissionStage();
    };
}

// FUNCTION: 0x00472280
Renderer::SubmissionStage::SubmissionStage()
{
    unk6c = 0;
    unk70 = 4;
    unk74 = 0;
    unk78 = 0;
}
