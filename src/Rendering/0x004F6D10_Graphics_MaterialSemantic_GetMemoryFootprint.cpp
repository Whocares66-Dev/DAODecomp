namespace Graphics {

class Footprint {
public:
    virtual ~Footprint();
    virtual void GetMemoryFootprint(int* a, int* b);
};

class MaterialSemantic {
public:
    virtual ~MaterialSemantic();
    virtual void GetMemoryFootprint(int* first, int* second);
    int pad0[5];
    int unk18;
    int unk1C;
    Footprint* unk20;
};

}

// FUNCTION: 0x004F6D10
void Graphics::MaterialSemantic::GetMemoryFootprint(int* first, int* second)
{
    int* p1 = first;
    *p1 = 0;
    int* p2 = second;
    *p2 = 0;
    *p1 = *p1 + 0x40;
    *p1 = *p1 + unk18 * 2;
    unk20->GetMemoryFootprint(reinterpret_cast<int*>(&first), reinterpret_cast<int*>(&second));
    *p1 = *p1 + (int)first;
    *p2 = *p2 + (int)second;
}
