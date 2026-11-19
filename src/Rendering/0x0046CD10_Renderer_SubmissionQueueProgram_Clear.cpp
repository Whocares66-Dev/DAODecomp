namespace Core {
struct VectorHolder {
    void VectorClear(int v);
};
}

namespace Renderer {
class SubmissionQueueProgram {
public:
    int pad0[2];
    void DeleteGroups(bool releaseStorage);
    int pad1[0x34 / 4 - 2];
    unsigned unk34;
    void SetActiveList(unsigned which);
    static void __fastcall BumpVersion();
    void Clear(bool releaseStorage);
};
}

// FUNCTION: 0x0046CD10
void Renderer::SubmissionQueueProgram::Clear(bool releaseStorage)
{
    reinterpret_cast<SubmissionQueueProgram*>((char*)this + 8)->DeleteGroups(releaseStorage);
    reinterpret_cast<Core::VectorHolder*>((char*)this + 0x44)->VectorClear(0);
    SetActiveList(0);
    unk34 = 0;
    BumpVersion();
}
