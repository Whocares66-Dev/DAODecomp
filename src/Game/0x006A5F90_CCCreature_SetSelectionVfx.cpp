namespace SmartData {
class Attribute {
public:
    int Get();
    int unk0;
};
}

class VfxManager {
public:
    static VfxManager* Get();
    void Remove(unsigned int id, bool flag);
    int Place(void* a, int id, int b, int c, int d, int e);
};

class VfxPlaceArgs {
public:
    int row;
    int attr;
    float one;
    int zero;
    VfxPlaceArgs() { one = 1.0f; zero = 0; }
    ~VfxPlaceArgs();
};

class CCCreature {
public:
    int pad0;
    SmartData::Attribute attr;      // 0x004
    char pad1[0xA08 - 8];
    int selectionVfxHandle;         // 0xA08
    int selectionVfxRow;            // 0xA0C
    void SetSelectionVfx(int param_1, bool param_2);
};

// FUNCTION: 0x006A5F90
void CCCreature::SetSelectionVfx(int param_1, bool param_2)
{
    if (selectionVfxRow != param_1 || param_2)
    {
        int id = selectionVfxHandle;
        if (id != -1)
        {
            VfxManager::Get()->Remove(id, false);
            selectionVfxRow = 0;
            selectionVfxHandle = -1;
        }
        if (param_1 != 0)
        {
            VfxPlaceArgs args;
            args.row = param_1;
            args.attr = attr.Get();
            selectionVfxHandle = VfxManager::Get()->Place(&args, -1, 0, 0, 0, 0);
        }
        selectionVfxRow = param_1;
    }
}
