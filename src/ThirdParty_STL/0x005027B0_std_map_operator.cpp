#include <map>
namespace Multithreading { struct SynchSafePointer { int pad[4]; }; }
struct ResourceHandle { int pad; ResourceHandle& operator=(const ResourceHandle&); };
struct Map : std::map<unsigned int, Multithreading::SynchSafePointer> {
    unsigned defaultKey;
    ResourceHandle value;
    Map& operator=(const Map& source);
};
// FUNCTION: 0x005027B0
Map& Map::operator=(const Map& source) {
    if (this != &source) {
        std::map<unsigned int, Multithreading::SynchSafePointer>::operator=(source);
        defaultKey = source.defaultKey;
        value = source.value;
    }
    return *this;
}
