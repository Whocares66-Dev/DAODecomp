namespace std { struct wstring { wstring(); ~wstring(); }; }
namespace ECBase { struct ECString : std::wstring { ECString() {} ~ECString(); ECString* Assign(const wchar_t*); }; }
namespace Physics {
class MaterialPrototype {
public:
    MaterialPrototype();
    __forceinline int InitInts() { unk30 = 0; unk34 = 0; return 0; }
    float unk0, unk4, unk8, unkC, unk10;
    int pad14[3];
    float unk20, unk24, unk28;
    int unk2C; volatile int unk30, unk34, unk38;
    ECBase::ECString name;
};
}
// FUNCTION: 0x0081CCF0
Physics::MaterialPrototype::MaterialPrototype()
    : unk0(0.0f), unk4(0.0f), unk8(0.0f), unkC(0.0f), unk10(0.0f), unk20(1.0f), unk24(0.0f), unk28(0.0f), unk38(InitInts())
{
    name.Assign(L"BADNAME");
}
