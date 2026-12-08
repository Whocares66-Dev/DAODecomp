#pragma once

namespace SmartData
{

// Storage that points at a value owned elsewhere (CCObject's Tag attribute,
// +0x78: the value pointer at +0x84 points at the object's tag text at +0xB8).
template <class T> class ExternalStorage
{
  public:
    ExternalStorage() : value(0)
    {
    }
    // The attribute's copy constructor passes the other attribute's pointer:
    // the copy starts unbound and does not point at the other owner's value
    // (CCObject's copy constructor 0x007515D0 copies its Tag attribute with
    // 0x007510E0, which stores 0).
    explicit ExternalStorage(const T *) : value(0)
    {
    }

    T *StoragePtr()
    {
        return this->value;
    }
    const T *StoragePtr() const
    {
        return this->value;
    }

    T *value;
};

} // namespace SmartData
