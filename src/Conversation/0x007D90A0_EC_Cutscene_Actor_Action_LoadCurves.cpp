#include <windows.h>
extern "C" void _invalid_parameter_noinfo();

namespace std {
template <class T>
class vector {
public:
    void* proxy;
    T* first;
    T* last;
    T* end;
    void resize(unsigned int n);
    __forceinline T& operator[](unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
};
}

namespace ECBase {
template <class T>
class ECDynArray : public std::vector<T> {
public:
    T& operator[](unsigned int i) {
        if (i < size()) return std::vector<T>::operator[](i);
        return s_default;
    }
    static T s_default;
};
}

namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};
class StructReader {
public:
    void* GetTemplateView(void* out);
    void* ReadList(void* out, void* field);
};
class ListReader {
public:
    unsigned int* count;
    int pad[3];
    void* GetStructElement(void* out, unsigned int index);
    unsigned int GetCount() { return count ? *count : 0; }
    ~ListReader() {}
};
}

namespace EC {
namespace Cutscene {
class Curve {
public:
    Curve(void* gff4Struct);
    char pad[0x2c];
};
namespace Actor {
class Action {
public:
    char pad0[0x10];
    void* actor;
    bool firstFrame;
    char pad15[3];
    ECBase::ECDynArray<Curve*> curves;
    void LoadCurves(void* gffStruct);
};
}
}
}

void* operator_new(unsigned int size);

// FUNCTION: 0x007D90A0
void EC::Cutscene::Actor::Action::LoadCurves(void* gffStruct)
{
    Gff4::StructReader* reader = (Gff4::StructReader*)gffStruct;
    Gff4::ListReader list;
    struct { int a, b, c, d; } view;
    struct { int a, b, c, d; } elemBuf;
    reader->ReadList(&list, ((Gff4::TemplateView*)reader->GetTemplateView(&view))->FindFieldById(0x14b7));
    curves.resize(list.GetCount());
    for (unsigned int i = 0; i < list.GetCount(); ++i) {
        curves[i] = new Curve(list.GetStructElement(&elemBuf, i));
    }
}
