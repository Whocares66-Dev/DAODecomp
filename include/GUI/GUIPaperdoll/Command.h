#pragma once

namespace GUI {
namespace GUIPaperdoll {
class Command {
public:
    virtual ~Command();
    virtual void Execute() = 0;
    virtual void Finish();
};
}
}


