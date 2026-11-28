#pragma once
namespace SmartData
{
namespace CustomPolicyHelpers
{
template <class T> struct GetterFunctor
{
  public:
    virtual T Call() = 0;
    virtual ~GetterFunctor()
    {
    }
};
template <class T> struct SetterFunctor
{
  public:
    virtual void Call(T value) = 0;
    virtual ~SetterFunctor()
    {
    }
};
} // namespace CustomPolicyHelpers
} // namespace SmartData
