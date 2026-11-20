namespace std {
struct wstring { int pad[7]; ~wstring(); };
template<class A, class B> struct pair { A first; B second; ~pair(); };
}
namespace Multithreading { template<class T> class SynchSafePointer { public: ~SynchSafePointer(); int pad[2]; }; }
namespace Core { template<class T> class IndexedList { public: ~IndexedList(); int pad[13]; }; }
typedef std::pair<unsigned int, std::wstring> UIntString;
typedef std::pair<Multithreading::SynchSafePointer<int>, Core::IndexedList<UIntString> > Inner;
// FUNCTION: 0x0056A390 std::pair<std::wstring const,std::pair<Multithreading::SynchSafePointer<?>,Core::IndexedList<std::pair<unsigned int,std::wstring>>>>::~pair
template<class A, class B> std::pair<A,B>::~pair() {}
typedef std::pair<const std::wstring, Inner> Outer;
Outer::~pair() {}
