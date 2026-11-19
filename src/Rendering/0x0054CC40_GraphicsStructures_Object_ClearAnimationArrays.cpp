// Candidate for 0x0054CC40 GraphicsStructures::Object::ClearAnimationArrays.

namespace std {
template <class T>
struct vector {
    int _Myfirst;
    int _Mylast;
    int _Myend;
    int _Alloc;
    void resize(unsigned int newSize);
};
}

namespace ECBase {
template <class T>
struct ECDynArray {
    int data;
    int count;
    int capacity;
    int unk0C;
    void DeleteAll(bool deleteElements);
};
}

namespace GraphicsStructures {
class Object {
public:
    void ClearAnimationArrays();
private:
    int pad0[0x18c / 4];
    std::vector<int> unk18C;
    std::vector<float> unk19C;
    ECBase::ECDynArray<void*> unk1AC;
    int pad1[0x18 / 4];
    std::vector<unsigned char> exportValues;
    int pad2[0x14 / 4];
    ECBase::ECDynArray<void*> dependencies;
    int pad3[0x30 / 4];
    ECBase::ECDynArray<void*> boundingShapeObjects;
};
}

// FUNCTION: 0x0054CC40
void GraphicsStructures::Object::ClearAnimationArrays()
{
    unk18C.resize(0);
    unk19C.resize(0);
    exportValues.resize(0);
    unk1AC.DeleteAll(false);
    dependencies.DeleteAll(false);
    boundingShapeObjects.DeleteAll(false);
}
