namespace Graphics {
class MaterialLogicBlock {
public:
    void VisitShaders(void* arg);
};

class MaterialSemantic {
public:
    void NotifyPasses(void* arg);
    int pad0[8];
    MaterialLogicBlock* unk20;
};
}

// FUNCTION: 0x004F6AD0
void Graphics::MaterialSemantic::NotifyPasses(void* arg)
{
    if (unk20)
        unk20->VisitShaders(arg);
}
