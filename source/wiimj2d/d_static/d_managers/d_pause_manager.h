#pragma once

class PauseManager_c {
public:
    // Structors
    // ^^^^^^

    virtual ~PauseManager_c();

public:
    // Instance Methods
    // ^^^^^^

    /* 0x800D0C10 */
    void setPauseEnable(bool enable);

    /* 0x800D0CF0 */
    void SelectSoundSet(int button);

    /* 0x800D1350 */
    void setPause();

public:
    // Instance Variables
    // ^^^^^^

    /* 0x04 */ int  m_StageNo;
    /* 0x08 */ int  m_Button;
    /* 0x0C */ int  m_PlayerNo;
    /* 0x10 */ int  m_0x10;
    /* 0x14 */ int  m_SelectCancel;
    /* 0x18 */ u8   m_Flags;
    /* 0x19 */ bool m_IsAnm;
    /* 0x1A */ bool m_IsExit;
    /* 0x1B */ bool m_PauseRequest;
    /* 0x1C */ bool m_0x1C;
    /* 0x1D */ bool m_ForbidPause;

public:
    // Static Variables
    // ^^^^^^

    /* 0x8042A2B8 */ static PauseManager_c* m_instance;

    /* 0x8042A2C2 */ static bool            m_OtasukeAfter;
};
