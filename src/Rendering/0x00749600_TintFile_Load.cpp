namespace std {
    class wstring {
    public:
        char raw[0x1c];
        ~wstring();
    };
}

namespace Math {
    class VectorUA4f {
    public:
        int pad[4];
        VectorUA4f(const VectorUA4f& o);
    };
}

class TintBlock : public std::wstring {
public:
    Math::VectorUA4f f1c;
    Math::VectorUA4f f2c;
    Math::VectorUA4f f3c;
    Math::VectorUA4f f4c;
    Math::VectorUA4f f5c;
    Math::VectorUA4f f6c;
    Math::VectorUA4f f7c;
    Math::VectorUA4f f8c;
    Math::VectorUA4f f9c;
    Math::VectorUA4f fac;
};

class GraphicsStructures {
public:
    static void* __cdecl GetZeroVector4(void);
};

namespace Gff4 {
    class StructReader {
    public:
        int pad[4];
        void* ReadFloatVector4ById(void* out, unsigned int id, void* defaultValue);
    };
    class ImageView {
    public:
        void* data;
        unsigned int size;
        void* GetRootStructReader(void* out);
    };
}

extern int DAT_00AF046C;

class Resources {
public:
    void* resource;
    static Resources __cdecl Find(std::wstring* name, int type);
    void* Data();
    unsigned int Size();
    void Release();
    ~Resources() { Release(); }
};

struct Vec4Temp {
    float x, y, z, w;
};
__declspec(align(16)) struct Vec4Aligned {
    float x, y, z, w;
};

class TintFile {
public:
    bool Load(TintBlock* block, std::wstring* name);
};

// FUNCTION: 0x00749600
bool TintFile::Load(TintBlock* block, std::wstring* name)
{
    if (*(int*)(name->raw + 0x14) != 0) {
        Resources res = Resources::Find(name, DAT_00AF046C);
        if (res.resource != 0) {
            Gff4::ImageView view;
            unsigned int size = res.Size();
            view.data = res.Data();
            view.size = size;
            if (view.data != 0 && size > 0x1c &&
                *(int*)view.data == 0x20464647 &&
                ((int*)view.data)[1] == 0x302e3456) {
                struct Locals { Gff4::StructReader reader; Vec4Temp one; Vec4Aligned out; } locals;
                view.GetRootStructReader(&locals.reader);

                block->f1c.Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f*)locals.reader.ReadFloatVector4ById(&locals.one, 0x36b8, GraphicsStructures::GetZeroVector4()));
                block->f2c.Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f*)locals.reader.ReadFloatVector4ById(&locals.one, 0x36b9, GraphicsStructures::GetZeroVector4()));

                locals.one.w = locals.one.z = locals.one.y = locals.one.x = 1.0f;
                block->f4c.Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f*)locals.reader.ReadFloatVector4ById(&locals.out, 14000, &locals.one));
                locals.one.w = locals.one.z = locals.one.y = locals.one.x = 1.0f;
                block->f5c.Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f*)locals.reader.ReadFloatVector4ById(&locals.out, 0x36b1, &locals.one));
                locals.one.w = locals.one.z = locals.one.y = locals.one.x = 1.0f;
                block->f6c.Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f*)locals.reader.ReadFloatVector4ById(&locals.out, 0x36b2, &locals.one));
                locals.one.w = locals.one.z = locals.one.y = locals.one.x = 1.0f;
                block->f3c.Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f*)locals.reader.ReadFloatVector4ById(&locals.out, 0x36b6, &locals.one));
                locals.one.w = locals.one.z = locals.one.y = locals.one.x = 1.0f;
                block->f8c.Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f*)locals.reader.ReadFloatVector4ById(&locals.out, 0x36b3, &locals.one));
                locals.one.w = locals.one.z = locals.one.y = locals.one.x = 1.0f;
                block->f9c.Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f*)locals.reader.ReadFloatVector4ById(&locals.out, 0x36b4, &locals.one));
                locals.one.w = locals.one.z = locals.one.y = locals.one.x = 1.0f;
                block->fac.Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f*)locals.reader.ReadFloatVector4ById(&locals.out, 0x36b5, &locals.one));
                locals.one.w = locals.one.z = locals.one.y = locals.one.x = 1.0f;
                block->f7c.Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f*)locals.reader.ReadFloatVector4ById(&locals.out, 0x36b7, &locals.one));
                return true;
            }
        }
    }
    return false;
}

