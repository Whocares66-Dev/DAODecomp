#include <hash_map>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Graphics/IMemoryFootprint.h"
#include "Multithreading/SynchSafePointerList.h"
#include "Multithreading/SynchSafePointer.h"

template <> std::vector<ECBase::ECString>::~vector();
template <> __forceinline ECBase::ECDynArray<ECBase::ECString>::~ECDynArray()
{
}
template <> void ECBase::ECDynArray<ECBase::ECString>::Clear(bool);

template <class V> class StringMap
{
  public:
    class Map : public stdext::hash_map<ECBase::ECString, V>
    {
      public:
        typedef stdext::hash_map<ECBase::ECString, V> Base;
        struct VecAccess : public Base::_Myvec
        {
            __forceinline void AssignInlined(unsigned count, const typename Base::_Myvec_value_type &value)
            {
                typename Base::_Myvec_value_type copy = value;
                typename Base::_Myvec::iterator stop = this->end();
                typename Base::_Myvec::iterator start = this->begin();
                this->erase(start, stop);
                this->_Insert_n(this->begin(), count, copy);
            }
        };
        __forceinline void ClearInlined()
        {
            this->_List.clear();
            static_cast<VecAccess &>(this->_Vec).AssignInlined(9, this->end());
            this->_Mask = 1;
            this->_Maxidx = 1;
        }
    };
    typedef std::pair<typename Map::iterator, bool> Position;

    ~StringMap();
    Map map;
    ECBase::ECString defaultName;
    V defaultValue;

    __forceinline Position FirstPosition()
    {
        Position pos;
        if (!map.empty())
        {
            pos.first = map.begin();
            pos.second = true;
        }
        return pos;
    }

    __forceinline V &GetValueOrDefault(const Position &pos)
    {
        if (pos.second)
            return pos.first->second;
        return defaultValue;
    }

    __forceinline void Next(Position &pos)
    {
        if (pos.second)
        {
            ++pos.first;
            if (pos.first == map.end())
                pos.second = false;
        }
    }
};

namespace GraphicsStructures
{

class Morph : public virtual Multithreading::SynchSafePointerList<Morph>
{
  public:
    class NodeInfo : public Graphics::IMemoryFootprint
    {
      public:
        virtual ~NodeInfo();
        virtual void GetMemoryFootprint(int *, int *);
        void Release(int releaseGpu);
        int unk4[8];
    };

    virtual ~Morph();
    virtual void GetMemoryFootprint(int *, int *);
    ECBase::ECString name;
    StringMap<NodeInfo> info;
    int manager;
    ECBase::ECDynArray<ECBase::ECString> v90, vA0;
    StringMap<std::pair<Multithreading::SynchSafePointer<void>, StringMap<void *> > > mapB0;
};
} // namespace GraphicsStructures

typedef StringMap<std::pair<Multithreading::SynchSafePointer<void>, StringMap<void *> > >::Map MorphMapB0;
template <> void MorphMapB0::_Mylist::clear();
template <>
MorphMapB0::_Myvec::iterator MorphMapB0::_Myvec::erase(MorphMapB0::_Myvec::iterator, MorphMapB0::_Myvec::iterator);
template <>
void MorphMapB0::_Myvec::_Insert_n(MorphMapB0::_Myvec::iterator, MorphMapB0::_Myvec::size_type,
                                   const MorphMapB0::_Myvec::value_type &);

namespace GraphicsStructures
{
// FUNCTION: 0x0056EC40
Morph::~Morph()
{
    if (manager)
    {
        StringMap<NodeInfo>::Position pos = info.FirstPosition();
        while (pos.second)
        {
            info.GetValueOrDefault(pos).Release(manager);
            info.Next(pos);
        }
    }
    v90.Clear(false);
    vA0.Clear(false);
    mapB0.map.ClearInlined();
}
} // namespace GraphicsStructures
