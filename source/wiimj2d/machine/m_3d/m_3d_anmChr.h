#pragma once

#include "m_3d_bmdl.h"
#include "m_3d_fanm.h"
#include <nw4r/g3d/g3d_resanmchr.h>

namespace m3d {

class anmChr_c : public fanm_c {
public:
    /* 0x800D5590 (weak, d_player_model_base.o) */
    anmChr_c();
    ~anmChr_c() override;

    int getType() const override;

    /* 0x80165210 */
    bool create(nw4r::g3d::ResMdl, nw4r::g3d::ResAnmChr i_resAnm, mAllocator_c*, u32*);
    void setAnm(bmdl_c&, nw4r::g3d::ResAnmChr i_resAnm, playMode_e);
    void setAnmAfter(bmdl_c&, nw4r::g3d::ResAnmChr i_resAnm, playMode_e);
    void setFrmCtrlDefault(nw4r::g3d::ResAnmChr&, m3d::playMode_e);
};

} // namespace m3d
