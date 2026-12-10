#pragma once

#include "m_3d_bmdl.h"
#include "m_3d_fanm.h"
#include <nw4r/g3d/g3d_resanmvis.h>

namespace m3d {

class anmVis_c : public fanm_c {
public:
    virtual ~anmVis_c();

    int getType() const override;

    bool create(nw4r::g3d::ResMdl, nw4r::g3d::ResAnmVis i_resAnm, mAllocator_c*, u32*);
    void setAnm(m3d::bmdl_c&, nw4r::g3d::ResAnmVis i_resAnm, m3d::playMode_e);
    void setFrmCtrlDefault(nw4r::g3d::ResAnmVis&, m3d::playMode_e);
};

} // namespace m3d
