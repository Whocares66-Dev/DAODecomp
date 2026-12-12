#pragma once
#include <algorithm>
#include <vector>

namespace ECBase
{
template <class T> class ECDynArray : public std::vector<T>
{
  public:
    ECDynArray(unsigned int count = 0);
    ECDynArray(const ECDynArray &other);
    // one COMDAT per element type (<ECBase::ECString> 0x00A6CA10, <unsigned int>
    // 0x00A6CA90: MovementAnimController's static tables): an empty vector, then
    // the range assignment when there are items
    ECDynArray(const T *items, unsigned int count)
    {
        if (items)
        {
            this->assign(items, items + count);
        }
    }
    ECDynArray &operator=(const ECDynArray &other);
    void ReserveIfAboveSize(unsigned int n);
    // 0x0079DE70 (<std::pair<unsigned int,CCVisualEffect*>>): grow the capacity
    // to n when above the current size
    void Reserve(unsigned int n);
    // 0x00825E90 (<Physics::Contact>): address-library name for Reserve on the
    // contact vector
    void ReserveContactVector(unsigned int n);
    void ClearStorage(bool releaseMemory);
    ~ECDynArray();
    static T s_default;
    // 0x00634DB0 (<unsigned int>): __cdecl, the first argument unused, the array second; the address library
    // names it ClearAndFree (Reset 0x004ACAC0 has the same shape for <int>).
    static void __cdecl ClearAndFree(int unused, ECDynArray *self);
    // the vector's first and last words as engine code reads them (e.g.
    // GameModeCutscene::Update 0x00692C60 copies the start before adding the
    // index, which no vector member does): a derived class can read the protected
    // words
    __forceinline T *RawFirst() const
    {
        return this->_Myfirst;
    }
    __forceinline T *RawLast() const
    {
        return this->_Mylast;
    }
    __forceinline T *&RawFirstRef()
    {
        return this->_Myfirst;
    }
    __forceinline T *&RawLastRef()
    {
        return this->_Mylast;
    }
    __forceinline T &ElementAt(unsigned int n)
    {
        return std::vector<T>::operator[](n);
    }
    // The element count as engine code computes it inline: the start is tested,
    // then the end is read into the result (`first ? last - first : 0`; e.g.
    // CCArea::RaycastAllSegmentWalk 0x006851D0). VC8's own size()
    // (`_Myfirst == 0 ? 0 : _Mylast - _Myfirst`) allocates the registers the
    // other way round. The name is INFERRED; the out-of-line copies with this
    // body are GetCount (e.g. <unsigned char> 0x00474F20).
    __forceinline unsigned int Count() const
    {
        return this->_Myfirst ? (unsigned int)(this->_Mylast - this->_Myfirst) : 0;
    }
    // checked as the exe has it (e.g.
    // GraphicsStructures::SetNodeTreeFloatParameter 0x00555D30): the element by
    // pointer arithmetic when the index is in range (size() tests the null
    // start), else the static default vector::size()'s body, written out: the
    // exe's inline element access stays inline in functions that call the
    // out-of-line std::vector<T>::size (e.g. ChunkPool<160>::~ChunkPool
    // 0x006C3A30 calls size out of line in its loop condition and tests the index
    // inline in the same iteration)
    __forceinline unsigned int InlineSize() const
    {
        return this->_Myfirst == 0 ? 0 : (unsigned int)(this->_Mylast - this->_Myfirst);
    }
    __forceinline T &operator[](unsigned int n)
    {
        if (n < InlineSize())
            return CheckedAt(n);
        return s_default;
    }
    __forceinline T &CheckedAt(unsigned int n)
    {
        if (!(n < InlineSize()))
            _invalid_parameter_noinfo();
        return *(this->_Myfirst + n);
    }

    __forceinline const T &operator[](unsigned int n) const
    {
        if (n < size())
            return std::vector<T>::operator[](n);
        return s_default;
    }
    // Out of line, one COMDAT per element type (e.g. <unsigned int> 0x005C1770,
    // <ECBase::ECString*> 0x00A2DAB0; thiscall, ret 4): the element's address when
    // the index is in range (size() tests the null start), else s_default's.
    T *At(unsigned int n);
    const T *At(unsigned int n) const;
    // At's body inline: the callers the exe inlines it in
    // (Console::GetMatchingNames 0x00843AF0, IsObjectBound 0x007D05B0,
    // ReadRimTreesFromCifs 0x005FF100, ...) match with this, not with At.
    __forceinline T *GetOrDefault(unsigned int n)
    {
        if (this->_Myfirst != 0 && n < this->size())
            return &ElementAt(n); // the null test is in the exe (0x0060FDA0)
        return &s_default;
    }
    __forceinline const T *GetData() const
    {
        if (!this->empty())
            return &*this->begin();
        return 0;
    }
    // the first element or 0 (inline in the scene code: ISceneInstance
    // 0x00538E50's light walk, CRoom::TakeInObjects). Begin and End are plain
    // inline: VC8 chooses per call whether to expand them (Object::
    // BindEmittersToFollowedActorShapes 0x00548A70 and BindEmittersToPhysics
    // 0x0054DD80 call them out of line, 0x005484F0 / 0x00548540 / 0x00599D50)
    inline T *Begin()
    {
        if (!this->empty())
            return &this->front();
        return 0;
    }
    // one past the last element or 0 (inline in Object::AddMorphTargets
    // 0x0054EE40's child walks, 0x0054F000)
    inline T *End()
    {
        if (this->InlineSize() != 0)
            return &this->back() + 1;
        return 0;
    }
    // StartElement (0x0050D090) passes a temporary to push_back. Its slot is
    // shared with the result of new during exception cleanup.
    __forceinline unsigned int Add(T value)
    {
        this->push_back(T(value));
        return Count() - 1;
    }
    void DeleteAllVirtual(unsigned char freeStorage); // e.g. <CreatureProperty*> 0x00796940:
                                                      // deletes through the vftable
    T &Back();
    T *GetLast(); // 0x006EF030 (<ConversationRecord*>)
    bool Contains(const T &value);
    // 0x008663A0 (<unsigned int>): __thiscall on the array, a linear search
    // returning bool: Conversation::WasLineUsedThisConversation 0x007F05B0
    // returns it with no conversion (PassesRoomTest 0x0053D210's test al,al;
    // setne al is its own `? true : false`)
    bool VectorContains(const T &value);
    // 0x004E9640 (<void*>, one folded body): removes the first element equal to
    // value; __thiscall on the array, the value passed by address
    // (Object::RemoveDependency 0x0054A280).
    void RemoveValue(const T &value);
    // 0x0046DCB0 (one folded body for pointer elements; EmitterManager::RemoveObject
    // 0x0046DF50 on splatEmitters and taskGroup.tasks, AnimSceneManagerDefault::RemoveObject
    // 0x00810E00 on taskGroup.tasks): __thiscall, ret 4, the value by address; the first
    // equal element is overwritten by the last and the size drops by one
    void RemoveValueUnordered(const T &value);
    // 0x006EEB10 (<ECBase::ECString>): out-of-line Vector_RemoveValue in
    // Journal::RemovePlotDestination.
    void Vector_RemoveValue(const T &value);
    void DeleteAll(bool deleteElements);
    // 0x0068F840 (one folded body for pointer elements; the address library's
    // ECDynArray<unk_ptr>::DestroyAll, signature `char freeStorage`): deletes
    // every non-null element through its virtual deleting destructor, then frees
    // the storage (erase and swap with an empty vector) or empties it
    // (resize(0)). Out of line; callers only call it.
    void DestroyAll(char freeStorage);
    void Remove(const T &value);
    void InsertAt(const T &value,
                  unsigned int index); // 0x006CE860 (void*): insert before index,
                                       // or push_back past the end
    // 0x005D2480 (one folded body for 4-byte elements): *first = &front, *last =
    // &back + 1, or both 0 when empty. Defined below, so every caller's unit sees
    // the body, as the original's template header gave it: EndFrame 0x00528BB0
    // schedules its loop and frame only with the body in its unit.
    void GetRange(T **first, T **last);
    // engine methods the exe has out of line (from the generated header's exe
    // evidence)
    unsigned int GetSize();
    unsigned int GetCount();
    T *GetAt(unsigned int index);
    void Clear();
    void Clear(bool release);
    void Resize(unsigned int count);
    void Resize(unsigned int count, T value);
    void RemoveAt(unsigned int index);      // 0x00A478E0 (<Waypoint>), 0x00807AE0 (<GUI::HeadPreset::ModelWeight>)
    void VectorEraseAt(unsigned int index); // 0x00847E80
    // 0x00A479A0 (<Waypoint>; 0x00617B30 for <std::pair<unsigned int,float>>): out
    // of line, erases `count` elements from index (clamped to the end) when the
    // start is set and the index is below the size
    void RemoveRange(unsigned int index, unsigned int count);
    // 0x0063C4B0 (<unsigned int>; <std::pair<unsigned int,unsigned int>>
    // 0x0062B140 has the same body with an 8-byte stride): __thiscall, ret 4, the
    // value passed by address; the index of the first equal element, or -1.
    int IndexOf(const T &value);
    // 0x0076B540 (<unsigned int>): __thiscall, ret 4, the value by address:
    // IndexOf, else the count (null start tested first) and push_back; returns
    // the element's index
    int FindOrAppend(const T &value);
    static void __cdecl Reset(int first, void *vec); // the first argument is unused (0x004ACAC0: vec
                                                     // is read at +0x28 past its own frame)
    // 0x0071D410 (one folded body; the library calls it std::vector<unsigned
    // int>::append): __thiscall, ret 4, the other array by address; appends its
    // elements (ItemLocation::MoveItemList adds a move's displaced items to its
    // own).
    void append(const ECDynArray *other)
    {
        size_t extra = 0;
        size_t current = this->size();
        extra = other->size();
        this->reserve(current + extra);
        this->insert(this->end(), other->begin(), other->end());
    }
    // 0x00541AA0 (<GraphicsStructures::EmitterAttachmentShape>,
    // ObjectNodeEmitter::BindToPhysicsShapes 0x005420F0):
    // __thiscall, ret 4: the vector's resize(count, T()) with a value-initialized
    // pad element
    void ResizeZeroFilled(unsigned int count);
    template <class Pred> void Sort(const Pred &pred)
    {
        std::sort(this->begin(), this->end(), pred);
    }
    // 0x00568570
    // (<Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint>>,
    // ObjectBlueprint::Instantiate 0x00568590): __thiscall, ret 4: operator=
    // 0x00568430 from the other array, then returns this
    ECDynArray &Assign(const ECDynArray &other);
    // 0x0062A150 (<std::pair<unsigned int,unsigned int>>): the null start tested,
    // then the count compared with 0
    bool IsEmpty();
    // 0x004ABFB0 / 0x005E01B0 / 0x005E0890 (<ECBase::ECString>,
    // <SmartData::Attribute<ECBase::ECString>>, <SmartData::Attribute<int>>):
    // __thiscall, ret 4, the other array by address; the vectors' std::operator==
    // (out of line: 0x004ABEF0, 0x005E0100, 0x005E0800)
    bool operator==(const ECDynArray &other);
    // 0x004ABFD0 / 0x005E0230 / 0x0076A2A0: the same 20-byte body in all three,
    // __thiscall, ret 4: operator== out of line, its result negated (neg al; sbb
    // eax,eax; add eax,1). Declared bool: all three match so
    // (Attribute<ECDynArray<ECString>>::Set 0x004AC7B0 calls it)
    bool operator!=(const ECDynArray &other);
    // 0x0050BA70 (<void*>; MaterialPassTemp::AddParam 0x0050BD20,
    // Object::RemoveAnimationTree 0x0054D320): __thiscall, ret 4; when the start
    // is set and the index in range, the last element moves into index and the
    // size drops by one (resize through std::vector<int>::resize 0x004A66D0)
    void RemoveAtSwap(unsigned int index);
    void SwapRemoveAt(unsigned int index); // 0x007D7AC0 (<Resources>)
    // 0x004F2EC0 (<Math::VectorUA4f>): out of line, the first element's address
    // or 0 when empty (Begin's body)
    T *DataOrNull();
};

// Each instance's out-of-range element: every unit that reads one instantiates it (a COMDAT the link keeps once).
template <class T> T ECDynArray<T>::s_default;

template <class T> bool ECDynArray<T>::operator==(const ECDynArray &other)
{
    return static_cast<const std::vector<T> &>(*this) == static_cast<const std::vector<T> &>(other);
}

template <class T> bool ECDynArray<T>::operator!=(const ECDynArray &other)
{
    return !operator==(other);
}

template <class T> ECDynArray<T>::~ECDynArray()
{
}

// Defined here, as the original's template header gave it (the body is the
// proven 0x0050BA70 one); the exe emits it out of line.
template <class T> void ECDynArray<T>::RemoveAtSwap(unsigned int index)
{
    if (this->_Myfirst == 0)
    {
        return;
    }
    if (!(index < this->size()))
    {
        return;
    }
    T &last = *(this->end() - 1);
    *(this->begin() + index) = last;
    this->resize(InlineSize() - 1, 0);
}

template <class T> void ECDynArray<T>::Resize(unsigned int count, T value)
{
    std::vector<T>::resize(count, value);
}

template <class T> void ECDynArray<T>::ResizeZeroFilled(unsigned int count)
{
    this->resize(count, T());
}

template <class T> ECDynArray<T> &ECDynArray<T>::Assign(const ECDynArray &other)
{
    static_cast<std::vector<T> &>(*this).operator=(other);
    return *this;
}

// The size test written out (vector::empty's body), so the out-of-line bodies are the exe's (DataOrNull 0x005C91F0,
// called by Object::BindEmittersToPhysics 0x0054DD80).
template <class T> T *ECDynArray<T>::DataOrNull()
{
    if (this->InlineSize() != 0)
        return &this->front();
    return 0;
}

template <class T> T *ECDynArray<T>::At(unsigned int n)
{
    if (n < this->size())
        return &std::vector<T>::operator[](n);
    return &s_default;
}

template <class T, class U> __forceinline void ECDynArrayResize(std::vector<T> &v, unsigned int n, U *const *)
{
    v.resize(n, static_cast<U *>(0));
}
template <class T> __forceinline void ECDynArrayResize(std::vector<T> &v, unsigned int n, const unsigned int *)
{
    v.resize(n, 0u);
}
template <class T> __forceinline void ECDynArrayResize(std::vector<T> &v, unsigned int n, const int *)
{
    v.resize(n, 0);
}
template <class T> __forceinline void ECDynArrayResize(std::vector<T> &v, unsigned int n, const void *)
{
    v.resize(n);
}

template <class T> __forceinline void ECDynArrayResizeDefault(std::vector<T> &v, unsigned int n)
{
    v.resize(n, T());
}

// Out of line, one COMDAT per element type (e.g. ECDynArray<Math::Float4>
// 0x0046C3B0, <ECBase::ECString> 0x0040D670): the base vector starts empty and
// the count is filled through resize, which VC8's own vector(n) never calls.
template <class T> ECDynArray<T>::ECDynArray(unsigned int count)
{
    if (count > 0)
    {
        ECDynArrayResizeDefault(*this, count);
    }
}

template <class T> __forceinline void ECDynArrayCopyAssign(ECDynArray<T> &dst, const ECDynArray<T> &src)
{
    static_cast<std::vector<T> &>(dst).operator=(src);
}

// Out of line (e.g. ECDynArray<ECBase::ECString> 0x004AC430): an empty vector,
// then the vector's assignment.
template <class T> ECDynArray<T>::ECDynArray(const ECDynArray &other)
{
    ECDynArrayCopyAssign(*this, other);
}

// Out of line, one COMDAT per element type (e.g. ECDynArray<PrereqItem>
// 0x0049C7E0, <ECBase::ECString> 0x004AC490, <Gff4::Template> 0x004DE3A0; about
// 30 in the exe): the vector's assignment, then this.
template <class T> ECDynArray<T> &ECDynArray<T>::operator=(const ECDynArray &other)
{
    ECDynArrayCopyAssign(*this, other);
    return *this;
}

// Out of line (e.g. ECDynArray<unsigned int> 0x00634F20,
// ECDynArray<Math::Float4> 0x00507F00).
template <class T> void ECDynArray<T>::Clear(bool release)
{
    if (release)
    {
        this->clear();
        std::vector<T>().swap(*this);
    }
    else if (this->InlineSize() != 0)
    {
        ECDynArrayResize(*this, 0, static_cast<const T *>(0));
    }
}

template <class T> T &ECDynArray<T>::Back()
{
    return this->size() ? this->back() : s_default;
}

// Out of line (0x008663A0 for <unsigned int>), its body visible to its callers:
// a caller's value then stays its own (CProjectileManager::RemoveProjectile
// 0x00679B90 tail-calls through its id's slot afterwards).
template <class T> bool ECDynArray<T>::VectorContains(const T &value)
{
    return std::find(this->begin(), this->end(), value) != this->end();
}

template <class T> bool ECDynArray<T>::Contains(const T &value)
{
    return std::find(this->begin(), this->end(), value) != this->end();
}

template <class T> void ECDynArray<T>::Remove(const T &value)
{
    this->erase(std::remove(this->begin(), this->end(), value), this->end());
}

template <class T> void ECDynArray<T>::GetRange(T **first, T **last)
{
    if (this->size() != 0)
    {
        *first = &*this->begin();
        *last = &*(this->end() - 1) + 1;
    }
    else
    {
        *first = 0;
        *last = 0;
    }
}

template <class T> unsigned int ECDynArray<T>::GetSize()
{
    return this->size();
}

template <class T> bool ECDynArray<T>::IsEmpty()
{
    return this->InlineSize() == 0;
}

template <class T> T *ECDynArray<T>::GetAt(unsigned int index)
{
    if (index < this->size())
    {
        return &this->CheckedAt(index);
    }
    return &s_default;
}

template <class T> const T *ECDynArray<T>::At(unsigned int n) const
{
    if (n < this->InlineSize())
    {
        if (!(n < this->InlineSize()))
            _invalid_parameter_noinfo();
        return this->_Myfirst + n;
    }
    return &s_default;
}

template <class T> T *ECDynArray<T>::GetLast()
{
    return &(this->size() ? this->back() : s_default);
}

template <class T> void ECDynArray<T>::Clear()
{
    this->Clear(false);
}

template <class T> void ECDynArray<T>::ClearStorage(bool releaseMemory)
{
    if (releaseMemory)
    {
        this->clear();
        std::vector<T>().swap(*this);
    }
    else if (!this->empty())
    {
        this->resize(0);
    }
}

template <class T> void ECDynArray<T>::Reserve(unsigned int n)
{
    if (n > this->size())
    {
        this->reserve(n);
    }
}

template <class T> void ECDynArray<T>::ReserveContactVector(unsigned int n)
{
    if (n > this->size())
    {
        this->reserve(n);
    }
}

template <class T> void ECDynArray<T>::RemoveAt(unsigned int index)
{
    if (index < this->size())
    {
        this->erase(this->begin() + index, this->begin() + index + 1);
    }
}

template <class T> void ECDynArray<T>::VectorEraseAt(unsigned int index)
{
    if (index < this->size())
    {
        this->erase(this->begin() + index, this->begin() + index + 1);
    }
}

template <class Iterator> static __forceinline Iterator ECDynArrayAdvanceIterator(Iterator it, unsigned int offset)
{
    it += offset;
    return it;
}

template <class T> void ECDynArray<T>::RemoveRange(unsigned int index, unsigned int count)
{
    if (this->RawFirst() && index < this->size())
    {
        if (index + count >= this->size())
            this->erase(ECDynArrayAdvanceIterator(this->begin(), index), this->end());
        else
            this->erase(ECDynArrayAdvanceIterator(this->begin(), index),
                        ECDynArrayAdvanceIterator(ECDynArrayAdvanceIterator(this->begin(), index), count));
    }
}

template <class T> void ECDynArray<T>::InsertAt(const T &value, unsigned int index)
{
    if (index < this->size())
    {
        this->insert(this->begin() + index, value);
    }
    else
    {
        this->push_back(value);
    }
}

template <class T> void ECDynArray<T>::RemoveValue(const T &value)
{
    this->erase(std::remove(this->begin(), this->end(), value), this->end());
}

template <class T> void ECDynArray<T>::RemoveValueUnordered(const T &value)
{
    typename std::vector<T>::iterator it = std::find(this->begin(), this->end(), value);
    if (it != this->end())
    {
        *it = this->back();
        this->resize(this->size() - 1, T());
    }
}

template <class T> void ECDynArray<T>::Vector_RemoveValue(const T &value)
{
    this->erase(std::remove(this->begin(), this->end(), value), this->end());
}

template <class T> int ECDynArray<T>::FindOrAppend(const T &value)
{
    int index = this->IndexOf(value);
    if (index != -1)
    {
        return index;
    }
    int result = this->RawFirst() == 0 ? 0 : (int)(this->RawLast() - this->RawFirst());
    this->push_back(value);
    return result;
}

template <class T> void ECDynArray<T>::DeleteAllVirtual(unsigned char freeStorage)
{
    const size_t count = this->size();
    for (size_t i = 0; i < count; ++i)
    {
        T elem = this->ElementAt(i);
        if (elem != 0)
        {
            delete elem;
        }
    }
    if (freeStorage)
    {
        this->clear();
        std::vector<T>().swap(*this);
    }
    else
    {
        this->resize(0, 0);
    }
}

template <class T> struct ECDynArrayDestroyElem
{
    static __forceinline void Destroy(T elem)
    {
        delete elem;
    }
};

template <> struct ECDynArrayDestroyElem<void *>
{
    struct VirtualDeletable
    {
        virtual ~VirtualDeletable()
        {
        }
    };
    static __forceinline void Destroy(void *elem)
    {
        delete static_cast<VirtualDeletable *>(elem);
    }
};

template <class T> void ECDynArray<T>::DestroyAll(char freeStorage)
{
    unsigned int count = this->size();
    for (unsigned int i = 0; i < count; ++i)
    {
        T elem = std::vector<T>::operator[](i);
        if (elem != 0)
        {
            ECDynArrayDestroyElem<T>::Destroy(elem);
        }
    }
    if (freeStorage)
    {
        this->erase(this->begin(), this->end());
        std::vector<T>().swap(*this);
        return;
    }
    this->resize(0);
}

template <class T> void ECDynArray<T>::SwapRemoveAt(unsigned int index)
{
    if (this->RawFirst() == 0)
    {
        return;
    }
    if (index < this->size())
    {
        T &last = *(this->end() - 1);
        *(this->begin() + index) = last;
        this->resize(this->InlineSize() - 1);
    }
}

template <class T> void __cdecl ECDynArray<T>::Reset(int first, void *vec)
{
    (void)first;
    *static_cast<ECDynArray<T> *>(vec) = ECDynArray<T>(0);
}

template <class T> unsigned int ECDynArray<T>::GetCount()
{
    return this->size();
}

template <class T> int ECDynArray<T>::IndexOf(const T &value)
{
    typename std::vector<T>::iterator it = std::find(this->begin(), this->end(), value);
    if (it == this->end())
    {
        return -1;
    }
    return it - this->begin();
}

template <class T> void ECDynArray<T>::ReserveIfAboveSize(unsigned int n)
{
    if (n > this->size())
    {
        this->reserve(n);
    }
}

template <class T> void ECDynArray<T>::Resize(unsigned int count)
{
    this->resize(count);
}

// CCParty and the exploration camera share this pointer-deleting loop at 0x006352C0.
template <class T> void ECDynArray<T>::DeleteAll(bool release)
{
    const size_t count = this->InlineSize();
    for (size_t i = 0; i < count; ++i)
    {
        T member = this->CheckedAt(i);
        delete member;
    }
    if (release)
    {
        this->clear();
        std::vector<T>().swap(*this);
    }
    else
    {
        this->resize(0, 0);
    }
}

// XMLToGff4Parsing.cpp (0x005B3F60).
template <> ECDynArray<unsigned short>::ECDynArray(unsigned int count);

// Defined out of line in src/Core/ECDynArray.cpp (0x0076B540); keeps callers from
// emitting an aux copy whose push_back target (0x006F1340) differs from 0x0049D170.
template <> int ECDynArray<unsigned int>::FindOrAppend(const unsigned int &value);
} // namespace ECBase
