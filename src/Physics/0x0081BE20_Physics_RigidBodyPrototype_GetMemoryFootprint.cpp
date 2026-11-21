extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(unsigned* sizeOut, unsigned* extraOut);
};
}

namespace Physics {
class ShapePrototype : public Graphics::IMemoryFootprint {};
class JointPrototype : public Graphics::IMemoryFootprint {};
class LinkedObjectPrototype {
public:
    virtual ~LinkedObjectPrototype();
    Graphics::IMemoryFootprint footprint;
};
}

namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;

    __forceinline unsigned size() const {
        return first == 0 ? 0 : last - first;
    }

    __forceinline T& at(unsigned i) {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }

    __forceinline T& operator[](unsigned i) {
        if (i < size())
            return at(i);
        return s_default;
    }
};
}

namespace ECBase {
template<class T> struct ECDynArray : public std::vector<T> {
    static T s_default;

    __forceinline T& operator[](unsigned i) {
        if (i < this->size())
            return this->at(i);
        return s_default;
    }
};
}

namespace Physics {
class RigidBodyPrototype : public Graphics::IMemoryFootprint {
public:
    std::vector<ShapePrototype*> v4;
    ECBase::ECDynArray<JointPrototype*> v14;
    ECBase::ECDynArray<LinkedObjectPrototype*> v24;
    char pad34[0x80 - 0x34];

    virtual void GetMemoryFootprint(unsigned* sizeOut, unsigned* extraOut);
};
}

// FUNCTION: 0x0081BE20
void Physics::RigidBodyPrototype::GetMemoryFootprint(unsigned* sizeOut, unsigned* extraOut)
{
    unsigned partSize, partExtra;
    *sizeOut = 0;
    *extraOut = 0;
    *sizeOut += sizeof(*this);

    int count0 = v4.size();
    for (int i = 0; i < count0; ++i) {
        v4[i]->GetMemoryFootprint(&partSize, &partExtra);
        *sizeOut += partSize;
        *extraOut += partExtra;
    }

    int count1 = v14.size();
    for (int i = 0; i < count1; ++i) {
        v14[i]->GetMemoryFootprint(&partSize, &partExtra);
        *sizeOut += partSize;
        *extraOut += partExtra;
    }

    int count2 = v24.size();
    for (int i = 0; i < count2; ++i) {
        v24[i]->footprint.GetMemoryFootprint(&partSize, &partExtra);
        *sizeOut += partSize;
        *extraOut += partExtra;
    }
}
