namespace Renderer {
    class SubmissionStage {
    public:
        void ClearQueue();
    };

    class SubmissionGroup {
    public:
        int unk0;
        SubmissionStage** first;
        SubmissionStage** last;
        __forceinline int SizeOf() const {
            return first == 0 ? 0 : ((char*)last - (char*)first) >> 2;
        }
        void ClearObjects();
    };
}

void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x0046EA40
void Renderer::SubmissionGroup::ClearObjects()
{
    Renderer::SubmissionStage** begin = first;
    int count = SizeOf();
    Renderer::SubmissionStage** base;
    if (begin != 0 && SizeOf() != 0) {
        if (begin > last) {
            _invalid_parameter_noinfo();
        }
        if (begin >= last) {
            _invalid_parameter_noinfo();
        }
        base = begin;
    } else {
        base = 0;
    }
    for (unsigned i = 0; i < (unsigned)count; ++i) {
        base[i]->ClearQueue();
    }
}
