#pragma once

namespace SmartData
{

template <class T> class InternalStorage
{
  public:
    InternalStorage()
    {
    }
    explicit InternalStorage(const T &initialValue) : value(initialValue)
    {
    }

    T *StoragePtr()
    {
        return &this->value;
    }
    const T *StoragePtr() const
    {
        return &this->value;
    }

    T value;
};

} // namespace SmartData
