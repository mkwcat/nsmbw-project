#pragma once

#include "m_allocator.h"
#include <egg/core/eggFrmHeap.h>
#include <nw4r/g3d/g3d_anmobj.h>

namespace m3d {

class banm_c {
public:
    banm_c() = default;
    virtual ~banm_c();

    virtual int getType() const ABSTRACT;
    virtual void remove();
    virtual void play();

    bool createAllocator(mAllocator_c* alloc, u32* pSize);
    bool IsBound() const;
    f32 getFrame() const;
    void setFrameOnly(f32);
    f32 getRate() const;
    void setRate(f32);

    nw4r::g3d::AnmObj* getAnimObj() const { return m_anmObj; }

protected:
    nw4r::g3d::AnmObj* m_anmObj = nullptr;
    EGG::FrmHeap*      m_heap   = nullptr;
    mAllocator_c       m_allocator;
};

} // namespace m3d
