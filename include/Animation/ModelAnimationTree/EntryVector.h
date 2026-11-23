#pragma once

#include <vector>
#include "Animation/ModelAnimationTree/Entry.h"

namespace Animation {
namespace ModelAnimationTree {

class EntryVector : public std::vector<Entry> {
public:
    EntryVector(unsigned int n);
    Entry* Back();
};

}
}
