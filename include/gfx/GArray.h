#ifndef INC_GARRAY_H
#define INC_GARRAY_H

#include "GTypes.h"
#include "GMemory.h"
#include <string.h>

// The exe's dynamic array storage: 12 bytes, element pointer, element count, capacity word. The capacity word's top
// two bits are the array's size policy: NoShrink keeps the buffer when the array shrinks, NoClear keeps it when the
// array is emptied. Each element type has its own Resize, Reserve and Clear in the exe (Resize 0x00934DA0 and
// Reserve 0x00985E80 for 4-byte elements).
template <class T> struct GArrayDataBase
{
    enum SizePolicy
    {
        Policy_NoClear = 1,  // keep the buffer when the array is emptied
        Policy_NoShrink = 2, // keep the buffer when the array shrinks
        Policy_Mask = 3,
        Policy_Shift = 30
    };
    enum
    {
        Capacity_Mask = 0x3FFFFFFF,
        Capacity_PolicyMask = 0xC0000000
    };

    T *Data;        // +0x00
    UPInt Size;     // +0x04
    UPInt Capacity; // +0x08, capacity | size policy << Policy_Shift

    GFC_MEMORY_REDEFINE_NEW(GArrayDataBase)

    GArrayDataBase() throw() : Data(0), Size(0), Capacity(0)
    {
    }
    // 0x009362A0 (4-byte elements).
    GArrayDataBase(const GArrayDataBase<T> &other) throw() : Data(0), Size(0), Capacity(0)
    {
        operator=(other);
    }
    ~GArrayDataBase() throw()
    {
        Clear();
    }

    SizePolicy GetSizePolicy() const
    {
        return (SizePolicy)((Capacity >> Policy_Shift) & Policy_Mask);
    }
    bool IsNoShrink() const
    {
        return (GetSizePolicy() & Policy_NoShrink) != 0;
    }
    bool IsNoClear() const
    {
        return (GetSizePolicy() & Policy_NoClear) != 0;
    }
    UPInt GetCapacity() const
    {
        return Capacity & Capacity_Mask;
    }

    // Sets Size, destructing removed and constructing added elements; reallocates through Reserve when the array
    // outgrows its buffer or shrinks to half of it. 0x00934DA0 (4-byte elements), 0x00934B50, 0x00934BF0,
    // 0x00924580, 0x00986B80, 0x009A9BA0 (other element types).
    void Resize(UPInt newSize);

    // Reallocates the buffer to newCapacity elements unless the size policy forbids it; a new buffer is zeroed.
    // Out of line at 0x00985E80 (4-byte elements), 0x00985F50 (12-byte elements); inlined where the capacity is a
    // constant (0x0096B440).
    void Reserve(UPInt newCapacity)
    {
        if (GetSizePolicy() != 0)
        {
            if (IsNoShrink() && newCapacity < GetCapacity())
                return;
            if (IsNoClear() && newCapacity == 0)
                return;
        }
        Capacity = (Capacity & Capacity_PolicyMask) | newCapacity;
        if (newCapacity == 0)
        {
            if (Data)
                GFREE(Data);
            Data = 0;
        }
        else if (Data)
            Data = (T *)GREALLOC(Data, sizeof(T) * newCapacity);
        else
        {
            Data = (T *)GALLOC(sizeof(T) * newCapacity);
            memset(Data, 0, sizeof(T) * newCapacity);
        }
    }

    // Resize(0), then frees the buffer even where the size policy kept it: the whole destruction of the array,
    // which the destructor calls. 0x009738F0.
    void Clear();

    // Element-wise copy after resizing to the source's size; out of line at 0x009356C0.
    void operator=(const GArrayDataBase<T> &other)
    {
        Resize(other.Size);
        for (UPInt i = 0; i < Size; i++)
            Data[i] = other[i];
    }

    // Grows by one and moves the tail up to make room at index; out of line at 0x009B06C0 (int elements).
    void InsertAt(UPInt index, const T &value)
    {
        Resize(Size + 1);
        if (index < Size - 1)
            memmove(Data + index + 1, Data + index, sizeof(T) * (Size - 1 - index));
        new (Data + index) T(value);
    }

    // Removes the element at index; removing the last one empties the array as Reserve(0) does (inlined in
    // GTextureImplNode::RemoveChangeHandler 0x00A277B0).
    GINLINE void RemoveAt(UPInt index)
    {
        if (Size == 1)
        {
            Size = 0;
            Reserve(0);
        }
        else
        {
            memmove(Data + index, Data + index + 1, sizeof(T) * (Size - 1 - index));
            --Size;
        }
    }

    T &operator[](UPInt index)
    {
        return Data[index];
    }
    const T &operator[](UPInt index) const
    {
        return Data[index];
    }
    void PushBack(const T &value)
    {
        UPInt size = Size + 1;
        Resize(size);
        Data[size - 1] = value;
    }
};

template <class T> void GArrayDataBase<T>::Resize(UPInt newSize)
{
    UPInt oldSize = Size;
    Size = newSize;
    UPInt i;
    for (i = newSize; i < oldSize; i++)
        (Data + i)->~T();
    UPInt capacity = GetCapacity();
    if (newSize == 0)
        Reserve(0);
    else if (Size <= capacity && Size > (capacity >> 1))
    {
    }
    else
        Reserve(Size + (Size >> 2));
    for (i = oldSize; i < newSize; i++)
        new (Data + i) T;
}

#endif
