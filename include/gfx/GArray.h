#ifndef INC_GARRAY_H
#define INC_GARRAY_H

#include "GTypes.h"
#include "GMemory.h"
#include <string.h>

// The exe's dynamic array storage: 12 bytes, element pointer, element count, capacity word. The capacity word's top
// two bits are the array's size policy: NoShrink keeps the buffer when the array shrinks, NoClear keeps it when the
// array is emptied (Resize 0x00934DA0, Reserve 0x00985E80). Every element type has its own Resize, Reserve and
// Clear in the exe; they are declared here and defined in the unit that holds them.
template <class T> struct GArrayDataBase
{
    enum SizePolicy
    {
        Policy_NoClear = 1,  // keep the buffer when the array is emptied
        Policy_NoShrink = 2, // keep the buffer when the array shrinks
        Policy_Shift = 30,
        Capacity_Mask = 0x3FFFFFFF,
        Capacity_PolicyMask = 0xC0000000
    };

    T *Data;        // +0x00
    UPInt Size;     // +0x04
    UPInt Capacity; // +0x08, capacity | size policy bits

    GFC_MEMORY_REDEFINE_NEW(GArrayDataBase)

    GArrayDataBase() throw() : Data(0), Size(0), Capacity(0)
    {
    }
    ~GArrayDataBase() throw()
    {
        Clear();
    }

    // Sets Size; grows or shrinks the buffer through Reserve(newSize + newSize / 4), constructing and destructing
    // elements of a non-POD type. 0x00934DA0 (pointer elements), 0x00934B50, 0x00934BF0, 0x00924580, 0x00986B80,
    // 0x009A9BA0 (other element types).
    void Resize(UPInt newSize);
    // Reallocates the buffer to newCapacity elements unless the size policy forbids it; a new buffer is zeroed.
    // Out of line at 0x00985E80 (4-byte elements), 0x00985F50 (12-byte elements); inlined where the capacity is a
    // constant (0x0096B440).
    void Reserve(UPInt newCapacity)
    {
        UPInt policy = GetPolicy();
        if (policy)
        {
            if (IsNoShrink(policy) && newCapacity < GetCapacity())
                return;
            if (IsNoClear(policy) && newCapacity == 0)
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
            Data = (T *)GREALLOC(Data, newCapacity * sizeof(T));
        else
        {
            Data = (T *)GALLOC(newCapacity * sizeof(T));
            memset(Data, 0, newCapacity * sizeof(T));
        }
    }
    // Resize(0), then frees the buffer even where the size policy kept it: the whole destruction of a POD array,
    // which the destructor calls. 0x009738F0.
    void Clear();

    static bool IsNoShrink(UPInt policy)
    {
        return (policy >> 1) & 1;
    }
    static bool IsNoClear(UPInt policy)
    {
        return policy & Policy_NoClear;
    }
    UPInt GetPolicy() const
    {
        return Capacity >> Policy_Shift;
    }
    UPInt GetCapacity() const
    {
        return Capacity & Capacity_Mask;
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

#endif
