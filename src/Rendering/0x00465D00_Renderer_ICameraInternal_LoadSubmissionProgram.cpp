namespace std {
struct wstring {
    wchar_t buf[8];
    int pad0;
    int size;
    int res;
    wstring(const wstring& other);
    ~wstring();
};
}

extern char* g_graphics;

namespace Renderer {
struct SubmissionQueueProgram {
    int pad0;
    int kind;
    bool Load(void* name, bool clearFirst);
};

struct ICameraInternal {
    int pad0[2];
    SubmissionQueueProgram* program;
    void LoadSubmissionProgram();
};
}

// FUNCTION: 0x00465D00
void Renderer::ICameraInternal::LoadSubmissionProgram()
{
    SubmissionQueueProgram* p = program;
    if (p) {
        int kind = p->kind;
        if (kind == 1) {
            std::wstring name(*(std::wstring*)(g_graphics + 0xd0));
            if (name.size != 0) {
                SubmissionQueueProgram* q = program;
                q->Load(&name, true);
            }
        }
    }
}
