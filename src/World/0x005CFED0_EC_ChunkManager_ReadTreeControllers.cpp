namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
};
}

namespace Gff4 {
class TemplateView {
public:
    int pad[4];
    void* FindFieldById(unsigned int fieldId);
};
class StructReader {
public:
    void* image;
    unsigned int imageSize;
    unsigned int typeIndex;
    void* dataPtr;
    TemplateView* GetTemplateView(void* out);
    void* ReadList(void* out, void* field);
    const wchar_t* ReadStringPtr(void* field, void* defaultValue);
    void* ReadFloatVector4(void* out, void* field, void* defaultValue);
};
class ListReader {
public:
    void* dataPtr;
    int pad[3];
    StructReader* GetStructElement(StructReader* out, unsigned int index);
};
}

struct Vec4 {
    float x, y, z, w;
};
__declspec(align(16)) struct Vec4A {
    float x, y, z, w;
};

namespace EC {
class ChunkManager {
public:
    char pad0[0x80];
    std::wstring* field80;
    int field84;
    char pad1[0x90 - 0x88];
    Vec4 field90;
    void ReadTreeControllers(void* gff);
};
}

// FUNCTION: 0x005CFED0
void EC::ChunkManager::ReadTreeControllers(void* gff)
{
    Gff4::StructReader* sr = (Gff4::StructReader*)gff;
    __declspec(align(16)) struct Locals {
        Vec4 out;

        union { Gff4::StructReader tmp; Vec4 def; } u;
        Gff4::ListReader list;
        Gff4::TemplateView view2;
    } l;
    sr->ReadList(&l.list, sr->GetTemplateView(&l.u.tmp)->FindFieldById(0xd1b));
    unsigned int* lp = (unsigned int*)l.list.dataPtr;
    if (lp != 0) {
        unsigned int count = *lp;
        if (count != 0) {
            this->field84 = count;
            std::wstring* arr = new std::wstring[count];
            this->field80 = arr;
            int i = 0;
            if (i < this->field84) {
            void* s = (void*)i;
            int off = 0;
            do {
                l.list.GetStructElement(&l.u.tmp, i);
                void* f2 = l.u.tmp.GetTemplateView(&l.out)->FindFieldById(0xd19);
                const wchar_t* str = l.u.tmp.ReadStringPtr(f2, &s);
                ((ECBase::ECString*)((char*)this->field80 + off))->Assign(str);
                off += 0x1c;
                ++i;
            } while (i < this->field84);
            }
        }
    }
    if (sr->GetTemplateView(&l.u.tmp)->FindFieldById(0xd31) != 0) {
        l.u.def.x = 0.0f;
        l.u.def.y = 0.0f;
        l.u.def.z = 0.0f;
        l.u.def.w = 1.0f;
        sr->ReadFloatVector4(&l.out, sr->GetTemplateView(&l.view2)->FindFieldById(0xd31), &l.u.def);
        if (&this->field90 != (Vec4*)&l.out) {
            this->field90 = *(Vec4*)&l.out;
        }
    }
}
