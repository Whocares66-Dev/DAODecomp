#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>

struct PrereqItem { int pad[1]; };

struct AddInXmlEntry {
    std::wstring w0;
    std::wstring w1;
    std::wstring w2;
    std::wstring w3;
    std::wstring w4;
    std::wstring w5;
    std::wstring w6;
    std::wstring w7;
    std::wstring w8;
    std::wstring w9;
    std::wstring w10;
    std::wstring w11;
    std::wstring w12;
    int unk16C[6];
    std::wstring w13;
    std::wstring w14;
    std::wstring w15;
    std::wstring w16;
    std::wstring w17;
    std::wstring w18;
    std::wstring w19;
    std::wstring w20;
    std::wstring w21;
    std::wstring w22;
    std::vector<PrereqItem> prereqs;
    int unk2AC[6];
    AddInXmlEntry();
    ~AddInXmlEntry();
};

class AddInsManager {
public:
    template<class T> void VectorClear(bool freeStorage);
};

// FUNCTION: 0x005F8ED0
template<class T> void AddInsManager::VectorClear(bool freeStorage)
{
    std::vector<T>& v = *(std::vector<T>*)this;
    if (freeStorage) {
        v.erase(v.begin(), v.end());
        std::vector<T> tmp;
        tmp.swap(v);
    } else {
        if (!v.empty()) {
            v.resize(0);
        }
    }
}

template void AddInsManager::VectorClear<AddInXmlEntry>(bool);
