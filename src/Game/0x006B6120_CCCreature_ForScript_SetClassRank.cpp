#include "SmartData/ObserverNotification.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};

template<class T, class Lookup = NoMemberLookup, class Storage = InternalStorage,
         class Notification = ObserverNotification>
class Attribute {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void SetValue(unsigned int v);
    __declspec(noinline) T Get() const { return value; }
    T& GetRef();
    int pad[2];
    T value;
};
}

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    void push_back(const T& value);
    __forceinline unsigned int size() const { return first == 0 ? 0 : last - first; }
    __forceinline T& operator[](unsigned int index) {
        if (!(index < size())) _invalid_parameter_noinfo();
        return first[index];
    }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    void RemoveAt(unsigned int index);
    __forceinline T& at(unsigned int index) {
        if (index < size()) return std::vector<T>::operator[](index);
        return s_default;
    }
    __forceinline unsigned int size() const { return first == 0 ? 0 : last - first; }
};
}

class ClassRank {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~ClassRank();
    ClassRank();
    char pad0[0x58 - 0x04];
    SmartData::Attribute<unsigned int> classId;   // 0x58
    SmartData::Attribute<unsigned int> rank;      // 0x68
};

class CCCreature {
public:
    char pad0[0x544];
    SmartData::Attribute<ECBase::ECDynArray<ClassRank*> > classRanks;  // 0x544
    void ForScript_SetClassRank(int classId, unsigned int rank);
};

__forceinline void AddClassRank(ECBase::ECDynArray<ClassRank*>* arr, ClassRank* __restrict created, ClassRank* added, unsigned int classId, unsigned int value)
{
    created->classId.SetValue((unsigned int)classId);
    created->rank.SetValue((unsigned int)value);
    arr->push_back(added);
}

// FUNCTION: 0x006B6120
void CCCreature::ForScript_SetClassRank(int classId, unsigned int rank)
{
    ECBase::ECDynArray<ClassRank*>* arr = &classRanks.GetRef();
    unsigned int count = arr->size();
    unsigned int index = 0;
    while (index < (unsigned int)count)
    {
        {
            ClassRank* cur = arr->at(index);
            if (cur != 0)
            {
                if ((int)cur->classId.Get() == classId)
                {
                    if (rank != 0)
                        cur->rank.SetValue((unsigned int)rank);
                    else
                    {
                        delete arr->at(index);
                        arr->RemoveAt(index);
                    }
                    goto done;
                }
            }
            index = index + 1;
        }
    }

    {
        unsigned int value = rank;
        ClassRank* __restrict created;
        if (value != 0)
        {
            created = new ClassRank();
            AddClassRank(arr, created, created, classId, value);
        }
    }
done:
    classRanks.NotifyObservers();
}

