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
    explicit ExternalStorage(T *source) : value(source)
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
