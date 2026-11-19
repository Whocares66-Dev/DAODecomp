// Candidate for 0x00472320 Renderer::SubmissionStage::DestroyContents.

namespace ECBase {
    class ECDynArray {
    public:
        void DeleteAll(bool deleteElements);
    };
}

class Core {
public:
    void VectorClear(char flag);
};

class RenderObject {
public:
    virtual void Release(bool deleteSelf);
};

namespace Renderer {
    class SubmissionStage {
    public:
        char pad0[0x10];
        char pad10[0x10];
        char pad20[0x10];
        char pad30[0x10];
        char pad40[0x10];
        int pad50[7];
        char pad6c[8];
        RenderObject* unk74;
        void DestroyContents();
    };
}

// FUNCTION: 0x00472320
void Renderer::SubmissionStage::DestroyContents()
{
    ((Core*)((char*)this + 0x10))->VectorClear(1);
    ((ECBase::ECDynArray*)this)->DeleteAll(true);
    ((ECBase::ECDynArray*)((char*)this + 0x20))->DeleteAll(true);
    ((ECBase::ECDynArray*)((char*)this + 0x40))->DeleteAll(true);
    ((ECBase::ECDynArray*)((char*)this + 0x30))->DeleteAll(true);
    if (unk74 != 0) {
        unk74->Release(true);
        unk74 = 0;
    }
}
