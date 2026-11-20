#include <list>
#include <string>
#include <utility>
namespace Multithreading { template<class T> struct SynchSafePointer { int data[2]; bool operator==(const SynchSafePointer&) const; bool operator<(const SynchSafePointer&) const; }; }
template<class T> struct StringMap { int data[18]; bool operator==(const StringMap&) const; bool operator<(const StringMap&) const; };
typedef std::pair<std::wstring, std::pair<Multithreading::SynchSafePointer<void>, StringMap<void> > > Value;
// FUNCTION: 0x0056E8A0 std::list<std::pair<std::basic_string<wchar_t>,std::pair<Multithreading::SynchSafePointer<void>,StringMap<void> > > >::_Buynode
template class std::list<Value>;



