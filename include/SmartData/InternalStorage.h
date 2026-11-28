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

    T value;
};

} // namespace SmartData
