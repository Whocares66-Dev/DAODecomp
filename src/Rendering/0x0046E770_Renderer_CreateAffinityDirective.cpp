class Renderer {
public:
    class ADAlways {
    public:
        ADAlways() {}
        virtual ~ADAlways() {}
    };
    class ADClassAffinity {
    public:
        ADClassAffinity(int a, int b) : unk8(b), unkC(a) {}
        virtual ~ADClassAffinity() {}
        int unk4;
        int unk8;
        int unkC;
    };
    class ADAttributeAffinity {
    public:
        ADAttributeAffinity(int a) : unk4(a) {}
        virtual ~ADAttributeAffinity() {}
        int unk4;
    };
    class ADMaterialNameAffinity {
    public:
        ADMaterialNameAffinity(const wchar_t* n);
        virtual ~ADMaterialNameAffinity() {}
        int pad[(0x20 - 4) / 4];
    };
    class ADSemanticNameAffinity {
    public:
        ADSemanticNameAffinity(const wchar_t* name);
        virtual ~ADSemanticNameAffinity() {}
        int unk4;
    };
    class ADIncludesSemanticAffinity {
    public:
        ADIncludesSemanticAffinity(const void* a);
        virtual ~ADIncludesSemanticAffinity() {}
        int pad[(0x10 - 4) / 4];
    };
    class ADNoShadowCastAffinity {
    public:
        ADNoShadowCastAffinity() {}
        virtual ~ADNoShadowCastAffinity() {}
    };
    class ADNodeShadowCasterAffinity {
    public:
        ADNodeShadowCasterAffinity(int partition);
        virtual ~ADNodeShadowCasterAffinity() {}
        int unk4;
    };
    class ADNodeInvisibleShadowCasterAffinity {
    public:
        ADNodeInvisibleShadowCasterAffinity(int partition);
        virtual ~ADNodeInvisibleShadowCasterAffinity() {}
        int unk4;
    };
    class ADMultiPassAffinity {
    public:
        ADMultiPassAffinity(unsigned char b) : unk4(b) {}
        virtual ~ADMultiPassAffinity() {}
        unsigned char unk4;
    };

    static void* __cdecl CreateAffinityDirective(int type, const void* arg);
};

// FUNCTION: 0x0046E770
void* __cdecl Renderer::CreateAffinityDirective(int type, const void* arg)
{
    switch (type) {
    case 0:
        return new ADAlways();
    case 1:
        return new ADClassAffinity(((const int*)arg)[1], ((const int*)arg)[0]);
    case 2:
        return new ADAttributeAffinity(((const int*)arg)[0]);
    case 3:
        return new ADMaterialNameAffinity((const wchar_t*)arg);
    case 4:
        return new ADSemanticNameAffinity((const wchar_t*)arg);
    case 5:
        return new ADIncludesSemanticAffinity(arg);
    case 6:
        return new ADNoShadowCastAffinity();
    case 7:
        return new ADNodeShadowCasterAffinity(*(const int*)arg);
    case 8:
        return new ADNodeInvisibleShadowCasterAffinity(*(const int*)arg);
    case 9:
        return new ADMultiPassAffinity(*(const unsigned char*)arg);
    }
    return 0;
}
