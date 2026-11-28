#ifndef INC_GCONTAINERS_H
#define INC_GCONTAINERS_H

#include <string.h>

template <class T> struct GPodAllocator;
template <class T> class GPodVector;

#ifndef GCONTAINERS_STANDALONE

#include "GTLTypes.h"
#include "GMemory.h"

template <class T> struct GPodAllocator
{

    static T *allocate_array(unsigned size)
    {
        T *v = (T *)GALLOC(sizeof(T) * size);

        return v;
    }
    static void free_array(T *v, unsigned size)
    {
        if (v)
        {
            GUNUSED(size);

            GFREE(v);
        }
    }
};

#else

template <class T> struct GPodAllocator
{
    static T *allocate_array(unsigned size)
    {
        return new T[size];
    }
    static void free_array(T *v, unsigned)
    {
        delete[] v;
    }
};
#endif

template <class T, unsigned S = 6> class GPodBVector
{
  public:
    enum BlockScale_e
    {
        BlockShift = S,
        BlockSize = 1 << BlockShift,
        BlockMask = BlockSize - 1
    };

    typedef T ValueType;

    ~GPodBVector()
    {
        if (NumBlocks)
        {
            T **blk = Blocks + NumBlocks - 1;
            while (NumBlocks--)
            {
                GPodAllocator<T>::free_array(*blk, BlockSize);
                --blk;
            }
            GPodAllocator<T *>::free_array(Blocks, MaxBlocks);
        }
    }

    GPodBVector() : Size(0), NumBlocks(0), MaxBlocks(0), Blocks(0), BlockPtrInc(BlockSize)
    {
    }

    GPodBVector(unsigned blockPtrInc) : Size(0), NumBlocks(0), MaxBlocks(0), Blocks(0), BlockPtrInc(blockPtrInc)
    {
    }

    void removeAll()
    {
        Size = 0;
    }
    void clear()
    {
        Size = 0;
    }

    void add(const T &val)
    {
        *dataPtr() = val;
        ++Size;
    }

    void push_back(const T &val)
    {
        add(val);
    }

    void removeLast()
    {
        if (Size)
            --Size;
    }

    void cutAt(unsigned size)
    {
        if (size < Size)
            Size = size;
    }

    void insertAt(unsigned pos, const T &val)
    {
        if (pos >= Size)
        {
            add(val);
        }
        else
        {
            dataPtr();
            ++Size;
            unsigned i;
            for (i = Size - 1; i > pos; --i)
            {
                at(i) = at(i - 1);
            }
            at(pos) = val;
        }
    }

    void removeAt(unsigned pos)
    {
        if (Size)
        {
            for (++pos; pos < Size; pos++)
            {
                at(pos - 1) = at(pos);
            }
            --Size;
        }
    }

    unsigned size() const
    {
        return Size;
    }

    const T &operator[](unsigned i) const
    {
        return Blocks[i >> BlockShift][i & BlockMask];
    }

    T &operator[](unsigned i)
    {
        return Blocks[i >> BlockShift][i & BlockMask];
    }

    const T &at(unsigned i) const
    {
        return Blocks[i >> BlockShift][i & BlockMask];
    }

    T &at(unsigned i)
    {
        return Blocks[i >> BlockShift][i & BlockMask];
    }

    T valueAt(unsigned i) const
    {
        return Blocks[i >> BlockShift][i & BlockMask];
    }

    const T &last() const
    {
        return (*this)[Size - 1];
    }

    T &last()
    {
        return (*this)[Size - 1];
    }

  private:
    GPodBVector(const GPodBVector<T, S> &v);
    const GPodBVector<T, S> &operator=(const GPodBVector<T, S> &v);

    void allocateBlock(unsigned nb)
    {
        if (nb >= MaxBlocks)
        {
            T **newBlocks = GPodAllocator<T *>::allocate_array(MaxBlocks + BlockPtrInc);

            if (Blocks)
            {
                memcpy(newBlocks, Blocks, NumBlocks * sizeof(T *));

                GPodAllocator<T *>::free_array(Blocks, MaxBlocks);
            }
            Blocks = newBlocks;
            MaxBlocks += BlockPtrInc;
        }
        Blocks[nb] = GPodAllocator<T>::allocate_array(BlockSize);
        NumBlocks++;
    }

    T *dataPtr()
    {
        unsigned nb = Size >> BlockShift;
        if (nb >= NumBlocks)
        {
            allocateBlock(nb);
        }
        return Blocks[nb] + (Size & BlockMask);
    }

    unsigned Size;
    unsigned NumBlocks;
    unsigned MaxBlocks;
    T **Blocks;
    unsigned BlockPtrInc;
};

template <class T> class GPodVector
{
  public:
    typedef T ValueType;

    ~GPodVector()
    {
        GPodAllocator<T>::free_array(Array, Capacity);
    }
    GPodVector() : Size(0), Capacity(0), Array(0)
    {
    }
    GPodVector(unsigned cap, unsigned extraTail = 0)
        : Size(0), Capacity(cap + extraTail), Array(GPodAllocator<T>::allocate_array(Capacity))
    {
    }

    GPodVector(const GPodVector<T> &v)
        : Size(v.Size), Capacity(v.Capacity), Array(Capacity ? GPodAllocator<T>::allocate_array(Capacity) : 0)
    {
        if (Size)
            memcpy(Array, v.Array, sizeof(ValueType) * Size);
    }

    void removeAll()
    {
        Size = 0;
    }

    void clear()
    {
        Size = 0;
    }

    void cutAt(unsigned num)
    {
        if (num < Size)
            Size = num;
    }

    void capacity(unsigned cap, unsigned extraTail = 0)
    {
        Size = 0;
        if (cap > Capacity)
        {
            GPodAllocator<T>::free_array(Array, Capacity);
            Capacity = cap + extraTail;
            Array = Capacity ? GPodAllocator<T>::allocate_array(Capacity) : 0;
        }
    }

    unsigned capacity() const
    {
        return Capacity;
    }

    void allocate(unsigned size, unsigned extraTail = 0)
    {
        capacity(size, extraTail);
        Size = size;
    }

    void zero()
    {
        memset(Array, 0, sizeof(T) * Size);
    }

    void add(const T &v)
    {
        Array[Size++] = v;
    }

    void push_back(const T &v)
    {
        Array[Size++] = v;
    }

    void insertAt(unsigned pos, const T &val)
    {
        if (pos >= Size)
        {
            Array[Size] = val;
        }
        else
        {
            memmove(Array + pos + 1, Array + pos, (Size - pos) * sizeof(T));
            Array[pos] = val;
        }
        ++Size;
    }

    unsigned size() const
    {
        return Size;
    }

    const GPodVector<T> &operator=(const GPodVector<T> &v)
    {
        if (&v != this)
        {
            capacity(v.Capacity);
            Size = v.Size;
            if (Size)
                memcpy(Array, v.Array, sizeof(ValueType) * Size);
        }
        return *this;
    }

    const T &operator[](unsigned i) const
    {
        return Array[i];
    }
    T &operator[](unsigned i)
    {
        return Array[i];
    }
    const T &at(unsigned i) const
    {
        return Array[i];
    }
    T &at(unsigned i)
    {
        return Array[i];
    }
    T value_at(unsigned i) const
    {
        return Array[i];
    }

    const T *data() const
    {
        return Array;
    }
    T *data()
    {
        return Array;
    }

  private:
    unsigned Size;
    unsigned Capacity;
    T *Array;
};

template <class T> class GArrayAdaptor
{
  public:
    typedef T ValueType;
    GArrayAdaptor() : Array(0), Size(0)
    {
    }
    GArrayAdaptor(T *ptr, unsigned size) : Array(ptr), Size(size)
    {
    }
    unsigned size() const
    {
        return Size;
    }
    const T &operator[](unsigned i) const
    {
        return Array[i];
    }
    T &operator[](unsigned i)
    {
        return Array[i];
    }

  private:
    T *Array;
    unsigned Size;
};

template <class T> class GConstArrayAdaptor
{
  public:
    typedef T ValueType;
    GConstArrayAdaptor() : Array(0), Size(0)
    {
    }
    GConstArrayAdaptor(const T *ptr, unsigned size) : Array(ptr), Size(size)
    {
    }
    unsigned size() const
    {
        return Size;
    }
    const T &operator[](unsigned i) const
    {
        return Array[i];
    }

  private:
    const T *Array;
    unsigned Size;
};

template <class T, int Extra = 5> class GPodVectorAdaptiveBounds
{
  public:
    ~GPodVectorAdaptiveBounds()
    {
        if (Array)
            GPodAllocator<T>::free_array(Array, UpperBound - LowerBound + 1);
    }

    GPodVectorAdaptiveBounds() : LowerBound(GFC_MAX_SINT32), UpperBound(GFC_MIN_SINT32), Array(0), Seed(0)
    {
    }
    int GetLowerBound() const
    {
        return LowerBound;
    }
    int GetUpperBound() const
    {
        return UpperBound;
    }

    const T &operator[](int i) const
    {
        return (i >= LowerBound && i <= UpperBound && LowerBound < UpperBound) ? Array[i - LowerBound] : Seed;
    }

    T &operator[](int idx)
    {
        int oldSize;
        int newSize;
        T *newArray;
        if (idx > UpperBound)
        {
            if (LowerBound > UpperBound)
            {
                LowerBound = UpperBound = idx;
                return Seed;
            }
            oldSize = UpperBound - LowerBound + 1;
            newSize = idx - LowerBound + 1;
            if (newSize < oldSize + Extra)
                newSize = oldSize + Extra;
            newArray = GPodAllocator<T>::allocate_array(newSize);
            if (Array)
            {
                memcpy(newArray, Array, oldSize * sizeof(T));
                GPodAllocator<T>::free_array(Array, oldSize);
            }
            else
            {
                newArray[0] = Seed;
                Seed = T(0);
            }
            memset(newArray + oldSize, 0, (newSize - oldSize) * sizeof(T));
            Array = newArray;
            UpperBound = LowerBound + newSize - 1;
            return Array[idx - LowerBound];
        }
        if (idx < LowerBound)
        {
            oldSize = UpperBound - LowerBound + 1;
            newSize = UpperBound - idx + 1;
            if (newSize < oldSize + Extra)
                newSize = oldSize + Extra;
            newArray = GPodAllocator<T>::allocate_array(newSize);
            if (Array)
            {
                memcpy(newArray + (newSize - oldSize), Array, oldSize * sizeof(T));
                GPodAllocator<T>::free_array(Array, oldSize);
            }
            else
            {
                newArray[newSize - 1] = Seed;
                Seed = T(0);
            }
            memset(newArray, 0, (newSize - oldSize) * sizeof(T));
            Array = newArray;
            LowerBound = UpperBound - (newSize - 1);
            return Array[idx - LowerBound];
        }
        return (LowerBound < UpperBound) ? Array[idx - LowerBound] : Seed;
    }

  private:
    int LowerBound;
    int UpperBound;
    T *Array;
    T Seed;
};

template <class T, unsigned BlockSize = 127> class GPodStructAllocator
{
  public:
    typedef T ValueType;

  private:
    struct BlockType
    {
        ValueType Data[BlockSize];
        BlockType *pNext;
    };

  public:
    ~GPodStructAllocator()
    {
        FreeAll();
    }

    GPodStructAllocator() : FirstBlock(0), LastBlock(0), NumElementsInBlock(BlockSize), FirstEmptySlot(0)
    {
    }

    void FreeAll()
    {
        BlockType *block = FirstBlock;
        while (block)
        {
            BlockType *next = block->pNext;
            GPodAllocator<BlockType>::free_array(block, 1);
            block = next;
        }
        FirstBlock = 0;
        LastBlock = 0;
        NumElementsInBlock = BlockSize;
        FirstEmptySlot = 0;
    }

    ValueType *Allocate()
    {
        if (FirstEmptySlot)
        {
            ValueType *ret = FirstEmptySlot;
            FirstEmptySlot = FirstEmptySlot->pNext;
            return ret;
        }
        if (NumElementsInBlock < BlockSize)
        {
            return &LastBlock->Data[NumElementsInBlock++];
        }

        BlockType *next = GPodAllocator<BlockType>::allocate_array(1);
        next->pNext = 0;
        if (LastBlock)
            LastBlock->pNext = next;
        else
            FirstBlock = next;
        LastBlock = next;
        NumElementsInBlock = 1;
        return &LastBlock->Data[0];
    }

    ValueType *Clone(const ValueType &v)
    {
        ValueType *ret = Allocate();
        *ret = v;
        return ret;
    }

    void Free(ValueType *element)
    {
        element->pNext = FirstEmptySlot;
        FirstEmptySlot = element;
    }

  private:
    GPodStructAllocator(const GPodStructAllocator<T, BlockSize> &v);
    const GPodStructAllocator<T, BlockSize> &operator=(const GPodStructAllocator<T, BlockSize> &v);

    BlockType *FirstBlock;
    BlockType *LastBlock;
    unsigned NumElementsInBlock;
    ValueType *FirstEmptySlot;
};

template <class T> struct GPodDListNode
{
    T *pPrev;
    T *pNext;
};

template <class T> class GPodDList
{
  public:
    typedef T ValueType;

    GPodDList()
    {
        Root.pNext = Root.pPrev = (ValueType *)&Root;
    }

    void RemoveAll()
    {
        Root.pNext = Root.pPrev = (ValueType *)&Root;
    }

    const ValueType *GetFirst() const
    {
        return Root.pNext;
    }
    const ValueType *GetLast() const
    {
        return Root.pPrev;
    }
    ValueType *GetFirst()
    {
        return Root.pNext;
    }
    ValueType *GetLast()
    {
        return Root.pPrev;
    }

    bool IsFirst(const ValueType *p) const
    {
        return p == Root.pNext;
    }
    bool IsLast(const ValueType *p) const
    {
        return p == Root.pPrev;
    }
    bool IsNull(const ValueType *p) const
    {
        return p == (const ValueType *)&Root;
    }

    inline static const ValueType *GetPrev(const ValueType *p)
    {
        return p->pPrev;
    }
    inline static const ValueType *GetNext(const ValueType *p)
    {
        return p->pNext;
    }
    inline static ValueType *GetPrev(ValueType *p)
    {
        return p->pPrev;
    }
    inline static ValueType *GetNext(ValueType *p)
    {
        return p->pNext;
    }

    void PushFront(ValueType *p)
    {
        p->pNext = Root.pNext;
        p->pPrev = (ValueType *)&Root;
        Root.pNext->pPrev = p;
        Root.pNext = p;
    }

    void PushBack(ValueType *p)
    {
        p->pPrev = Root.pPrev;
        p->pNext = (ValueType *)&Root;
        Root.pPrev->pNext = p;
        Root.pPrev = p;
    }

    void Remove(ValueType *p)
    {
        p->pPrev->pNext = p->pNext;
        p->pNext->pPrev = p->pPrev;
    }

    void BringToFront(ValueType *p)
    {
        Remove(p);
        PushFront(p);
    }

    void SendToBack(ValueType *p)
    {
        Remove(p);
        PushBack(p);
    }

  private:
    GPodDList(const GPodDList<T> &v);
    const GPodDList<T> &operator=(const GPodDList<T> &v);

    GPodDListNode<ValueType> Root;
};

template <class T, class Accessor> class GPodDList2
{
  public:
    typedef T ValueType;

    inline static void SetPrev(ValueType *self, ValueType *what)
    {
        Accessor::SetPrev(self, what);
    }
    inline static void SetNext(ValueType *self, ValueType *what)
    {
        Accessor::SetNext(self, what);
    }
    inline static const ValueType *GetPrev(const ValueType *self)
    {
        return Accessor::GetPrev(self);
    }
    inline static const ValueType *GetNext(const ValueType *self)
    {
        return Accessor::GetNext(self);
    }
    inline static ValueType *GetPrev(ValueType *self)
    {
        return Accessor::GetPrev(self);
    }
    inline static ValueType *GetNext(ValueType *self)
    {
        return Accessor::GetNext(self);
    }

    GPodDList2()
    {
        SetPrev(&Root, &Root);
        SetNext(&Root, &Root);
    }

    void RemoveAll()
    {
        SetPrev(&Root, &Root);
        SetNext(&Root, &Root);
    }

    const ValueType *GetFirst() const
    {
        return GetNext(&Root);
    }
    const ValueType *GetLast() const
    {
        return GetPrev(&Root);
    }
    ValueType *GetFirst()
    {
        return GetNext(&Root);
    }
    ValueType *GetLast()
    {
        return GetPrev(&Root);
    }

    bool IsFirst(const ValueType *p) const
    {
        return p == GetNext(&Root);
    }
    bool IsLast(const ValueType *p) const
    {
        return p == GetPrev(&Root);
    }
    bool IsNull(const ValueType *p) const
    {
        return p == &Root;
    }

    void PushFront(ValueType *p)
    {
        SetNext(p, GetNext(&Root));
        SetPrev(p, &Root);
        SetPrev(GetNext(&Root), p);
        SetNext(&Root, p);
    }

    void PushBack(ValueType *p)
    {
        SetPrev(p, GetPrev(&Root));
        SetNext(p, &Root);
        SetNext(GetPrev(&Root), p);
        SetPrev(&Root, p);
    }

    void InsertBefore(ValueType *existing, ValueType *newOne)
    {
        ValueType *prev = GetPrev(existing);
        SetNext(newOne, existing);
        SetPrev(newOne, prev);
        SetNext(prev, newOne);
        SetPrev(existing, newOne);
    }

    void InsertAfter(ValueType *existing, ValueType *newOne)
    {
        ValueType *next = GetNext(existing);
        SetPrev(newOne, existing);
        SetNext(newOne, next);
        SetPrev(next, newOne);
        SetNext(existing, newOne);
    }

    void Remove(ValueType *p)
    {
        SetNext(GetPrev(p), GetNext(p));
        SetPrev(GetNext(p), GetPrev(p));
    }

    void BringToFront(ValueType *p)
    {
        Remove(p);
        PushFront(p);
    }

    void SendToBack(ValueType *p)
    {
        Remove(p);
        PushBack(p);
    }

  private:
    GPodDList2(const GPodDList2<T, Accessor> &v);
    const GPodDList2<T, Accessor> &operator=(const GPodDList2<T, Accessor> &v);

    ValueType Root;
};

template <class VectorType> class GVectorSliceAdaptor
{
  public:
    typedef typename VectorType::ValueType ValueType;

    GVectorSliceAdaptor(VectorType &vector, unsigned start, unsigned size) : Vector(vector), Start(start), Size(size)
    {
    }

    unsigned size() const
    {
        return Size;
    }
    const ValueType &operator[](unsigned i) const
    {
        return Vector[Start + i];
    }
    ValueType &operator[](unsigned i)
    {
        return Vector[Start + i];
    }
    const ValueType &at(unsigned i) const
    {
        return Vector[Start + i];
    }
    ValueType &at(unsigned i)
    {
        return Vector[Start + i];
    }
    ValueType valueAt(unsigned i) const
    {
        return Vector[Start + i];
    }

  private:
    VectorType &Vector;
    unsigned Start;
    unsigned Size;
};

namespace GAlg
{

template <class CDst, class CSrc> void CopyContainer(CDst &dst, const CSrc &src)
{
    unsigned i;
    dst.removeAll();
    for (i = 0; i < src.size(); i++)
        dst.add(src[i]);
}

template <class T> inline void SwapElements(T &a, T &b)
{
    T temp = a;
    a = b;
    b = temp;
}

template <class Array, class Less> void QuickSort(Array &arr, Less less, int limit = 0)
{
    enum
    {
        Threshold = 9
    };

    if (limit == 0)
        limit = (int)arr.size();
    if (limit < 2)
        return;

    int stack[80];
    int *top = stack;
    int base = 0;

    for (;;)
    {
        int len = limit - base;

        int i;
        int j;
        int pivot;

        if (len > Threshold)
        {

            pivot = base + len / 2;
            SwapElements(arr[base], arr[pivot]);

            i = base + 1;
            j = limit - 1;

            if (less(arr[j], arr[i]))
                SwapElements(arr[j], arr[i]);
            if (less(arr[base], arr[i]))
                SwapElements(arr[base], arr[i]);
            if (less(arr[j], arr[base]))
                SwapElements(arr[j], arr[base]);

            for (;;)
            {
                do
                    i++;
                while (less(arr[i], arr[base]));
                do
                    j--;
                while (less(arr[base], arr[j]));

                if (i > j)
                {
                    break;
                }

                SwapElements(arr[i], arr[j]);
            }

            SwapElements(arr[base], arr[j]);

            if (j - base > limit - i)
            {
                top[0] = base;
                top[1] = j;
                base = i;
            }
            else
            {
                top[0] = i;
                top[1] = limit;
                limit = j;
            }
            top += 2;
        }
        else
        {

            j = base;
            i = j + 1;

            for (; i < limit; j = i, i++)
            {
                for (; less(arr[j + 1], arr[j]); j--)
                {
                    SwapElements(arr[j + 1], arr[j]);
                    if (j == base)
                    {
                        break;
                    }
                }
            }
            if (top > stack)
            {
                top -= 2;
                base = top[0];
                limit = top[1];
            }
            else
            {
                break;
            }
        }
    }
}

template <class Array, class Less> void InsertionSort(Array &arr, Less less)
{
    int j = 0;
    int i = j + 1;
    int size = arr.size();

    for (; i < size; j = i, i++)
    {
        for (; less(arr[j + 1], arr[j]); j--)
        {
            SwapElements(arr[j + 1], arr[j]);
            if (j <= 0)
            {
                break;
            }
        }
    }
}

template <class Array, class Equal> unsigned RemoveDuplicates(Array &arr, Equal equal)
{
    if (arr.size() < 2)
        return arr.size();

    unsigned i, j;
    for (i = 1, j = 1; i < arr.size(); i++)
    {
        typename Array::ValueType &e = arr[i];
        if (!equal(e, arr[i - 1]))
        {
            arr[j++] = e;
        }
    }
    return j;
}

template <class Array, class Value, class Less> unsigned LowerBound(const Array &arr, const Value &val, Less less)
{
    int len = arr.size();
    int first = 0;
    int half;
    int middle;

    while (len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if (less(arr[middle], val))
        {
            first = middle + 1;
            len = len - half - 1;
        }
        else
        {
            len = half;
        }
    }
    return first;
}

template <class Array, class Value, class Less> unsigned UpperBound(const Array &arr, const Value &val, Less less)
{
    int len = arr.size();
    int first = 0;
    int half;
    int middle;

    while (len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if (less(val, arr[middle]))
        {
            len = half;
        }
        else
        {
            first = middle + 1;
            len = len - half - 1;
        }
    }
    return first;
}

template <class Array> void ReverseElements(Array &arr, int from, int to)
{
    int u = arr.size() - 1;
    if (from < 0)
        from = 0;
    if (from > u)
        from = u;
    if (to < 0)
        to = 0;
    if (to > u)
        to = u;
    while (from < to)
    {
        SwapElements(arr[from], arr[to]);
        ++from;
        --to;
    }
}

template <class Array> void ReverseContainer(Array &arr)
{
    int from = 0;
    int to = arr.size() - 1;
    while (from < to)
    {
        SwapElements(arr[from], arr[to]);
        ++from;
        --to;
    }
}

} // namespace GAlg

#endif
