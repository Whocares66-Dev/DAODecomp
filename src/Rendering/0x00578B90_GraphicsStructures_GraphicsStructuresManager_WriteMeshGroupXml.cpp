// Candidate for 0x00578B90 GraphicsStructures::GraphicsStructuresManager::WriteMeshGroupXml

namespace Math {
struct Vector4f { float x, y, z, w; };
}

namespace std {
template<class C> struct char_traits {};
template<class C, class T> class basic_ostream {
public:
    basic_ostream<C, T>& operator<<(unsigned int value);
    basic_ostream<C, T>& operator<<(float value);
};
template<class C, class T> basic_ostream<C, T>& operator<<(basic_ostream<C, T>& os, const C* text);
}

typedef std::basic_ostream<wchar_t, std::char_traits<wchar_t> > WOStream;

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
    ECDynArray(const ECDynArray& source);
    void* At(unsigned int index);
    static unsigned int s_default;
    int unk0;
    unsigned int count;
    int unk8;
    ~ECDynArray();
};
template<> class ECDynArray<unsigned int> {
public:
    int unk0;
    unsigned int* first;
    unsigned int* last;
    unsigned int* end;
    static unsigned int s_default;
    __forceinline int size() const { return first == 0 ? 0 : last - first; }
    __forceinline unsigned int& operator[](unsigned int i) { if (!(i < (unsigned int)size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline unsigned int& At(unsigned int i) { if (first == 0 || i >= (unsigned int)size()) return s_default; return (*this)[i]; }
};

}

namespace GraphicsStructures {
template<class T> class Array {
public:
    Array(const ECBase::ECDynArray<Math::Vector4f>& source);
    ~Array();
    Math::Vector4f* first;
    Math::Vector4f* end;
};

class GraphicsStructuresManager {
public:
    void WriteMeshGroupXml(void* stream, void* name, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6);
};
}

// FUNCTION: 0x00578B90
void GraphicsStructures::GraphicsStructuresManager::WriteMeshGroupXml(void* stream, void* name, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6)
{
    WOStream* os = (WOStream*)stream;
    unsigned int nameLen = *(unsigned int*)((char*)name + 0x18);
    const wchar_t* nameText = nameLen >= 8 ? *(const wchar_t**)((char*)name + 4) : (const wchar_t*)((char*)name + 4);
    *os << L"<MeshGroup Name=\"" << nameText << L"\">\n";
    unsigned int count;
    count = *(unsigned int*)((char*)a1 + 4);
    if (count > 0) {
        *os << L"<Data Semantic=\"POSITION\" Type=\"Float4\" ElementCount=\"" << count << L"\">\n";
        *os << L"<![CDATA[";
        for (unsigned int i = 0; i < count; ++i) {
            ECBase::ECDynArray<Math::Vector4f>* arr = (ECBase::ECDynArray<Math::Vector4f>*)a1;
            float w = *(float*)((char*)arr->At(i) + 12);
            float z = *(float*)((char*)arr->At(i) + 8);
            float y = *(float*)((char*)arr->At(i) + 4);
            float x = *(float*)arr->At(i);
            *os << x << L" " << y << L" " << z << L" " << w << L"\n";
        }
        *os << L"]]>\n" << L"</Data>\n";
    }
    count = *(unsigned int*)((char*)a5 + 4);
    if (count > 0) {
    for (unsigned int j = 0; j < count; ++j) {
        ECBase::ECDynArray<ECBase::ECDynArray<Math::Vector4f> >* arrays = (ECBase::ECDynArray<ECBase::ECDynArray<Math::Vector4f> >*)a5;
        ECBase::ECDynArray<Math::Vector4f> local(*(ECBase::ECDynArray<Math::Vector4f>*)arrays->At(j));
        unsigned int n = local.count;
        *os << L"<Data Semantic=\"TEXCOORD\" Type=\"Float2\" ElementCount=\"" << n << L"\">\n";
        *os << L"<![CDATA[";
        for (unsigned int i = 0; i < n; ++i) {
            float* v = (float*)local.At(i);
            float y = v[1];
            float x = v[0];
            *os << x << L" " << y << L"\n";
        }
        *os << L"]]>\n" << L"</Data>\n";
    }
    }
    count = *(unsigned int*)((char*)a3 + 4);
    if (count > 0) {
        *os << L"<Data Semantic=\"TANGENT\" Type=\"Float4\" ElementCount=\"" << count << L"\">\n";
        *os << L"<![CDATA[";
        for (unsigned int i = 0; i < count; ++i) {
            ECBase::ECDynArray<Math::Vector4f>* arr = (ECBase::ECDynArray<Math::Vector4f>*)a3;
            float w = *(float*)((char*)arr->At(i) + 12);
            float z = *(float*)((char*)arr->At(i) + 8);
            float y = *(float*)((char*)arr->At(i) + 4);
            float x = *(float*)arr->At(i);
            *os << x << L" " << y << L" " << z << L" " << w << L"\n";
        }
        *os << L"]]>\n" << L"</Data>\n";
    }
    count = *(unsigned int*)((char*)a4 + 4);
    if (count > 0) {
        *os << L"<Data Semantic=\"BINORMAL\" Type=\"Float4\" ElementCount=\"" << count << L"\">\n";
        *os << L"<![CDATA[";
        for (unsigned int i = 0; i < count; ++i) {
            ECBase::ECDynArray<Math::Vector4f>* arr = (ECBase::ECDynArray<Math::Vector4f>*)a4;
            float w = *(float*)((char*)arr->At(i) + 12);
            float z = *(float*)((char*)arr->At(i) + 8);
            float y = *(float*)((char*)arr->At(i) + 4);
            float x = *(float*)arr->At(i);
            *os << x << L" " << y << L" " << z << L" " << w << L"\n";
        }
        *os << L"]]>\n" << L"</Data>\n";
    }
    count = *(unsigned int*)((char*)a2 + 4);
    if (count > 0) {
        *os << L"<Data Semantic=\"NORMAL\" Type=\"Float4\" ElementCount=\"" << count << L"\">\n";
        *os << L"<![CDATA[";
        for (unsigned int i = 0; i < count; ++i) {
            ECBase::ECDynArray<Math::Vector4f>* arr = (ECBase::ECDynArray<Math::Vector4f>*)a2;
            float w = *(float*)((char*)arr->At(i) + 12);
            float z = *(float*)((char*)arr->At(i) + 8);
            float y = *(float*)((char*)arr->At(i) + 4);
            float x = *(float*)arr->At(i);
            *os << x << L" " << y << L" " << z << L" " << w << L"\n";
        }
        *os << L"]]>\n" << L"</Data>\n";
    }
    ECBase::ECDynArray<unsigned int>* indices = (ECBase::ECDynArray<unsigned int>*)a6;
    unsigned int n = indices->size();
    if (n > 0) {
        *os << L"<Data Semantic=\"Indices\" IndexType=\"Index32\" IndexCount=\"" << n << L"\">\n";
        *os << L"<![CDATA[";
        for (unsigned int i = 0; i < n / 3; ++i) {
            *os << indices->At(i*3) << L" " << indices->At(i*3+1) << L" " << indices->At(i*3+2) << L"\n";
        }
        *os << L"]]>\n" << L"</Data>\n";
    }
    *os << L"</MeshGroup>";
}

