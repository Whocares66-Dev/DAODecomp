#include <map>
#include <string>
#include <vector>
class RIMTree;
template<class V> class WStringMap {
public:
    std::map<std::wstring,V> map;
    int unkC[7];
    V fallback;
};
class RIMTree {
public:
    std::wstring name;
    WStringMap<RIMTree*> children;
    void AppendChildren(std::vector<RIMTree*>* outVector);
};
// FUNCTION: 0x00A58FC0
void RIMTree::AppendChildren(std::vector<RIMTree*>* outVector) {
    struct Scan { std::map<std::wstring,RIMTree*>::const_iterator it; unsigned char valid; } scan;
    WStringMap<RIMTree*>& childMap = children;
    if (childMap.map.size() != 0) {
        scan.it = childMap.map.begin();
        scan.valid = true;
        while (scan.valid) {
            unsigned char valid = scan.valid;
            RIMTree** value = valid ? const_cast<RIMTree**>(&scan.it->second) : &children.fallback;
            outVector->push_back(*value);
            if (!valid) break;
            ++scan.it;
            if (scan.it == children.map.end()) break;
        }
    }
}
