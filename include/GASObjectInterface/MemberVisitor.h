#pragma once

namespace GASObjectInterface {
struct MemberVisitor {
    ~MemberVisitor() {}
    virtual void vfunction1() = 0;
    virtual MemberVisitor* vfunction1(unsigned char flags);
};
}
