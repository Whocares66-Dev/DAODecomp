namespace GraphicsStructures {
class Object {
public:
    class ExportCopy {
    public:
        bool flag;
        int unk4;
        int unk8;
        ExportCopy() : flag(false), unk4(0), unk8(0) {}
        ~ExportCopy() {}
    };
};
}

namespace std {
template <class T>
class vector {
public:
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    vector() { unk4 = 0; unk8 = 0; unkC = 0; }
    ~vector();
    void resize(unsigned int n, T v);
};
}

namespace ECBase {
template <class T>
class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int count);
};
}

// FUNCTION: 0x0054C960
template <>
ECBase::ECDynArray<GraphicsStructures::Object::ExportCopy>::ECDynArray(unsigned int count)
{
    if (count > 0) {
        resize(count, GraphicsStructures::Object::ExportCopy());
    }
}
