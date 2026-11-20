#include <map>
#include <string>
class Processor { public: virtual ~Processor(); };
typedef std::map<std::wstring, Processor*> ProcessorMap;
__forceinline ProcessorMap::iterator CopyIterator(ProcessorMap::iterator it) { return it; }
// Finds a registered processor, deletes it, and erases its map entry.
// FUNCTION: 0x004E6F50
void __fastcall FUN_004E6F50(ProcessorMap* processors, void*, const std::wstring& key) {
    ProcessorMap::iterator it = CopyIterator(processors->find(key));
    if (it != processors->end()) {
        delete it->second;
        processors->erase(it);
    }
}
