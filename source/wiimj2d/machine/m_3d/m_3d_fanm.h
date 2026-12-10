#pragma once

#include "m_3d_banm.h"

namespace m3d {

enum playMode_e {
    PLAY_MODE_0,
    PLAY_MODE_1,
    PLAY_MODE_2,
    PLAY_MODE_3,
    PLAY_MODE_4,
};

class fanm_c : public banm_c {
public:
    fanm_c();
    ~fanm_c() override;

    void play() override;

    void set(f32, playMode_e, f32, f32);
    void set2(f32, playMode_e, f32, f32, f32);
    void setFrame(f32);
    void setFrameOnly(f32);
    bool isStop() const;
    bool checkFrame(f32) const;

    void setPlayMode(
        playMode_e mode
    ) {
        m_playMode = mode;
    }

    f32 getFrameMax() { return m_frameMax; }

    f32 getFrameStart() { return m_frameStart; }

private:
    f32 m_frameMax;
    f32 m_frameStart;
    f32 m_currentFrame;
    u8  m_playMode;
};

} // namespace m3d
