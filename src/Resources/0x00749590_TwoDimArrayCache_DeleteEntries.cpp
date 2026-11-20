#include <list>
class TwoDimArrayCache_Entry { public: virtual void Destroy(int); };
class TwoDimArrayCache { public: std::list<TwoDimArrayCache_Entry*> entryList; void DeleteEntries(); };
// FUNCTION: 0x00749590
void TwoDimArrayCache::DeleteEntries() {
    for (std::list<TwoDimArrayCache_Entry*>::iterator i = entryList.begin(); i != entryList.end(); ++i) {
        TwoDimArrayCache_Entry* e = *i; if (e) e->Destroy(1);
    }
    entryList.clear();
}

