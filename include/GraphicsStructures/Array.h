#pragma once

namespace GraphicsStructures
{
// The engine's growable array: data, size, capacity (12 bytes). Layout from the
// constructor 0x0053F3D0 and SetSize/PushBack 0x0053F400/0x00572830. Its
// members are out of line in the exe.
template <class T> class Array
{
  public:
    explicit Array(unsigned int capacity = 0);
    // out of line (<Math::Point4f> 0x00573200): zeroes data, then operator= from
    // the other (0x005728C0)
    Array(const Array &other);
    ~Array();
    void SetCapacity(unsigned int capacity);
    void SetSize(unsigned int size);
    void PushBack(const T &value);
    T &operator[](unsigned int index);
    const T &operator[](unsigned int index) const;
    Array &operator=(const Array &other);
    unsigned int GetCapacity(); // out of line, folded (folded get dword 0x8 0x007B51E0)

    T *data;               // +0x0
    unsigned int size;     // +0x4
    unsigned int capacity; // +0x8
};

// 0x005728B0 for 16-byte elements, folded with the mutable overload.
template <class T> const T &Array<T>::operator[](unsigned int index) const
{
    return data[index];
}
} // namespace GraphicsStructures
