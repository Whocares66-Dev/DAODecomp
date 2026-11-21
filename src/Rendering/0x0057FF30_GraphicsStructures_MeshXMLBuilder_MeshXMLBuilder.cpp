#define wstring vc8_wstring
#include <vector>
#undef wstring
namespace std { class wstring { public: int pad[7]; ~wstring(); }; }
namespace Multithreading { template<class T> class SynchSafePointer { public: void Release(); ~SynchSafePointer() { Release(); } }; }
namespace GraphicsStructures {
class XMLBuilder { public: virtual ~XMLBuilder() {} virtual void ReadAttributes(const wchar_t**) = 0; virtual void Finish() = 0; int pad4; };

__forceinline bool Different(std::vector<XMLBuilder*>::iterator a, std::vector<XMLBuilder*>::iterator b, unsigned p) { if (p == 0 || a._Mycont != b._Mycont) _invalid_parameter_noinfo(); return a._Myptr == b._Myptr; }
class MeshXMLBuilder : public XMLBuilder { public:
 std::wstring name; int pad24; Multithreading::SynchSafePointer<int> holder28; int pad2C; std::vector<XMLBuilder*> chunks;
 virtual ~MeshXMLBuilder(); virtual void ReadAttributes(const wchar_t**); virtual void Finish(); virtual void AddChunk(unsigned int); virtual void* TakeModel(void*);
};
}
// FUNCTION: 0x0057FF30
GraphicsStructures::MeshXMLBuilder::~MeshXMLBuilder() { for (std::vector<XMLBuilder*>::iterator it = chunks.begin(); !Different(it, chunks.end(), (unsigned)this + 0x30); ++it) { if ((unsigned)this + 0x30 == 0) _invalid_parameter_noinfo(); delete *it; } }









