#include "AnimModelLods.h"
#include "AnimModelLod.h"

// FUNCTION: 0x00A68A40
void AnimModelLods::PollLoads()
{
    typedef std::map<int, Graphics::IBaseObject*> LodModelMap;
    AnimModelLod** p = lodSlots;
    for (int level = 0; level < 4; ++level, ++p) {
        if (*p != 0) {
            AnimModel* model = 0;
            if ((*p)->Poll(&model)) {
                bool kept = false;
                unsigned char f1 = (unsigned char)(((*p)->flags >> 1) & 1);
                if (f1 != 0) {
                    kept = true;
                    pendingModel = (Graphics::IBaseObject*)model;
                    ActivatePendingModel(1, level);
                }
                if (((*p)->flags & 1) != 0) {
                    kept = true;
                    pendingModel = (Graphics::IBaseObject*)model;
                    ActivatePendingModel(0, level);
                }
                unsigned char f2 = (unsigned char)(((*p)->flags >> 2) & 1);
                if (f2 != 0) {
                    LodModelMap& models = reinterpret_cast<LodModelMap&>(mapA.entries);
                    if (models.insert(LodModelMap::value_type(level, (Graphics::IBaseObject*)model)).second == true) {
                        kept = true;
                    }
                }
                delete *p;
                *p = 0;
                if (!kept) {
                    Queue((Graphics::IBaseObject*)model);
                }
            }
        }
    }
}
