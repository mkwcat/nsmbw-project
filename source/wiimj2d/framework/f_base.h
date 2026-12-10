#pragma once

#include "f_base_id.h"
#include "f_manager.h"
#include "f_profile.h"
#include "slu/enumops.hpp"
#include <cstdlib>

class fArcLoad_c;

namespace EGG {
class FrmHeap;
}

/**
 * New class for storing extended data in base classes.
 */
class fExBase_c {
public:
    virtual ~fExBase_c() {}

    enum class BaseType_e : u8 {
        fBase,
        dActor,
    };

    BaseType_e mBaseType;
};

class fBase_c {
    SIZE_ASSERT(0x64);
    VTABLE(0x60, fBase_c, 0x80329758);

    friend class fManager_c;

public:
    // Structors
    // ^^^^^^

    /* 0x80161C10 */
    fBase_c();

    /**
     * 0x80162A00
     * Operator new override for all bases. Bases are allocated in mHeap::g_gameHeaps[0] in a
     * top-down direction, and are zero-initialized.
     */
    static void* operator new(size_t);

    /**
     * 0x80162A60
     * Operator delete override for all bases.
     */
    static void operator delete(void*);

public:
    // Constants and Types
    // ^^^^^^

    /**
     * The possible lifecycle states.
     */
    enum class LIFECYCLE_e {
        /**
         * The base's create operation has yet to conclude.
         */
        CREATING,
        /**
         * The base is in the main execution cycle.
         */
        ACTIVE,
        /**
         * The base's delete operation is about to run.
         */
        DELETING,
    };

    /**
     * The possible group types.
     */
    enum class GROUP_TYPE_e {
        /**
         * The base is a dBase_c "generic process".
         */
        OTHER,
        /**
         * The base is a dScene_c "scene".
         */
        SCENE,
        /**
         * The base is an dBaseActor_c "actor".
         */
        ACTOR,
    };

    /**
     * The possible operation results.
     */
    enum class MAIN_STATE_e {
        /**
         * The operation was canceled early.
         */
        CANCELED,
        /**
         * The operation could not be completed.
         */
        ERROR,
        /**
         * The operation was completed successfully.
         */
        SUCCESS,
        /**
         * The operation is waiting for something and cannot be completed yet.
         */
        WAITING,
    };

    /**
     * The possible operation step results.
     */
    enum class PACK_RESULT_e {
        /**
         * The step could not completed at this time.
         */
        NOT_READY = 0,
        /**
         * The step was completed successfully.
         */
        SUCCEEDED = 1,
        /**
         * The step could not be completed.
         */
        FAILED    = 2,
    };

    /**
     * Controls if the execute and draw operations should be skipped.
     */
    enum class CHILD_STOP_STATE_e : u8 {
        /**
         * Execution is disabled, and this is a root base.
         */
        ROOT_DISABLE_EXECUTE = 1,
        /**
         * Execution is disabled.
         */
        DISABLE_EXECUTE      = 2,
        /**
         * Drawing is disabled, and this is a root base.
         */
        ROOT_DISABLE_DRAW    = 4,
        /**
         * Drawing is disabled.
         */
        DISABLE_DRAW         = 8,
    };

protected:
    // Instance Variables
    // ^^^^^^

    /**
     * Unique ID that is incremented for every created base.
     */
    /* 0x00 */ fBaseID_e m_uniqueID;

    /**
     * The current unique ID.
     */
    /* 0x80429748 */ static fBaseID_e m_rootUniqueID;

    /**
     * A bitfield that configures the base's behaviour. (Represents nybbles 5 to 12 of Reggie's
     * spritedata).
     */
    /* 0x04 */ u32 m_param;

    /**
     * The base's profile name
     */
    /* 0x08 */ fProfName m_profName;

    /**
     * The base's lifecycle state. Value is a ::LIFECYCLE_e.
     */
    /* 0x0A */ u8 m_procStatus;

    /**
     * If deletion of the base was requested, but the corresponding operation has not been scheduled
     * yet.
     */
    /* 0x0B */ bool m_deleteReq;

    /**
     * If the create operation was completed, but scheduling the execute and draw operations isn't
     * possible at this time. If true, scheduling will be deferred to the next connect
     * operation.
     */
    /* 0x0C */ bool m_addExeReq;

    /**
     * If the create operation has not been completed, and rescheduling it isn't possible at this
     * time.If true, rescheduling will be deferred to the next connect
     * operation.
     */
    /* 0x0D */ bool m_addCreReq;

    /**
     * The base's group type. Value is a ::GROUP_TYPE_e.
     */
    /* 0x0E */ u8 m_groupType;

    /**
     * The operations to be skipped. Value is a ::PROC_DISABLE_e.
     */
    /* 0x0F */ CHILD_STOP_STATE_e m_childStopState;

    /**
     * The base's process manager.
     */
    /* 0x10 */ fManager_c m_manage;

    /* 0x50 */ union {
        fArcLoad_c* REMOVED(m_arcLoadP);
        fExBase_c*  m_exP;
    };

    /* @unused */
    /* 0x54 */ fLiMgBa_c m_line;

    /**
     * The base's dedicated heap.
     * @unused
     */
    /* 0x5C */ EGG::FrmHeap* m_heap;

private:
    // Static Variables
    // ^^^^^^

    /**
     * The temporary state value for the profile name.
     */
    /* 0x8042A678 */ static u16 m_tmpCtProfName;

public:
    // Virtual Functions
    // ^^^^^^

    /**
     * VT+0x08 0x80161EC0
     * do method for the create operation.
     */
    virtual PACK_RESULT_e create();

    /**
     * VT+0x0C 0x80161ED0
     * pre method for the create operation.
     */
    virtual PACK_RESULT_e preCreate();

    /**
     * VT+0x10 0x80161EE0
     * post method for the create operation.
     */
    virtual void postCreate(MAIN_STATE_e state);

    /**
     * VT+0x14 0x80161F70
     * do method for the delete operation. This method was renamed due to conflict with the delete
     * C++ keyword.
     */
    virtual PACK_RESULT_e doDelete();

    /**
     * VT+0x18 0x80162030
     * pre method for the delete operation.
     */
    virtual PACK_RESULT_e preDelete();

    /**
     * VT+0x1C 0x801620A0
     * post method for the delete operation.
     */
    virtual void postDelete(MAIN_STATE_e state);

    /**
     * VT+0x20 0x80162210
     * do method for the execute operation.
     */
    virtual PACK_RESULT_e execute();

    /**
     * VT+0x24 0x80162220
     * pre method for the execute operation.
     */
    virtual PACK_RESULT_e preExecute();

    /**
     * VT+0x28 0x80162250
     * post method for the execute operation.
     */
    virtual void postExecute(MAIN_STATE_e state);

    /**
     * VT+0x2C 0x80162310
     * do method for the draw operation.
     */
    virtual PACK_RESULT_e draw();

    /**
     * VT+0x30 0x80162320
     * pre method for the draw operation.
     */
    virtual PACK_RESULT_e preDraw();

    /**
     * VT+0x34 0x80162350
     * post method for the draw operation.
     */
    virtual void postDraw(MAIN_STATE_e state);

    /**
     * VT+0x38 0x80162410
     * Informs the base that it's about to be deleted.
     */
    virtual void deleteReady();

    /**
     * VT+0x3C 0x80162730
     * @unused Creates a heap of the given size for the base. If the requested heap space is not
     * available, the heap is adjusted to allocate all the available memory. If that also fails, the
     * base is deleted.
     *
     * @param size The heap's size, or -1 to allocate all available space.
     * @param parentHeap The parent heap, or nullptr to use the current heap.
     * @return If the heap creation was successful.
     */
    virtual bool entryFrmHeap(u32 size, void* parentHeap);

    /**
     * VT+0x40 0x80162930
     * @unused Creates a heap of the given size for the base. Unlike ::entryFrmHeap, the base is
     * immediately deleted if the requested space is not available.
     *
     * @param size The heap's size, or -1 to allocate all available space.
     * @param parentHeap The parent heap, or nullptr to use the current heap.
     * @return If the heap creation was successful.
     */
    virtual bool entryFrmHeapNonAdjust(u32 size, void* parentHeap);

    /**
     * VT+0x44 0x801629F0
     * @unused Does nothing.
     */
    virtual bool createHeap();

    /**
     * VT+0x48 0x80161D80
     * Destroys the base.
     */
    virtual ~fBase_c();

public:
    // Instance Methods
    // ^^^^^^

    [[nodiscard]] fBaseID_e getUniqueID() const { return m_uniqueID; }

    [[nodiscard]] u32 getParam() const { return m_param; }

    [[nodiscard]] fProfName getProfName() const { return m_profName; }

    [[nodiscard]] fExBase_c* getExP() { return m_exP; }

    [[nodiscard]] const fExBase_c* getExP() const { return m_exP; }

    /**
     * Checks if a flag is set in m_childStopState.
     */
    [[nodiscard]] bool isChildStopState(CHILD_STOP_STATE_e i_flag) const;

    /**
     * Sets a flag in m_childStopState.
     */
    void setChildStopState(CHILD_STOP_STATE_e i_flag);

    /**
     * Clears a flag in m_childStopState.
     */
    void clearChildStopState(CHILD_STOP_STATE_e i_flag);

    /**
     * Requests deletion of the base. Calling this function multiple times has no effect.
     */
    /* 0x80162650 */ void deleteRequest();

    /**
     * Gets the base's parent.
     */
    /* 0x801626D0 */ [[nodiscard]] fBase_c* getConnectParent() const;

    /**
     * Gets the base's first child.
     */
    /* 0x801626F0 */ [[nodiscard]] fBase_c* getConnectChild() const;

    /**
     * Gets the base's next sibling.
     */
    /* 0x80162710 */ [[nodiscard]] fBase_c* getConnectBrNext() const;

    /**
     * Checks if the base has at least one child in the LIFECYCLE_e::CREATING state.
     * @returns If such a child base exists.
     */
    /* 0x80162B60 */ [[nodiscard]] bool checkChildProcessCreateState() const;

public:
    // Static Methods
    // ^^^^^^

    /**
     * 0x80162C40
     * Creates a child base under the given parent.
     *
     * @param profName The base's profile name.
     * @param parent The base's parent. Must not be nullptr .
     * @param param The base's parameters.
     * @param groupType The base's group type.
     * @return A pointer to the instantiated base, or nullptr .
     */
    static fBase_c* createChild(fProfName profName, fBase_c* parent, u32 param, u8 groupType);

    /**
     * 0x80162C60
     * Creates a root base.
     *
     * @param profName The base's profile name.
     * @param param The base's parameters.
     * @param groupType The base's group type.
     * @return A pointer to the instantiated base, or nullptr .
     */
    static fBase_c* createRoot(fProfName profName, u32 param, u8 groupType);
};

ENUM_ALLOW_BITWISE(fBase_c::CHILD_STOP_STATE_e);

inline bool fBase_c::isChildStopState(
    CHILD_STOP_STATE_e i_flag
) const {
    return !!(m_childStopState & i_flag);
}

inline void fBase_c::setChildStopState(
    CHILD_STOP_STATE_e i_flag
) {
    m_childStopState |= i_flag;
}

inline void fBase_c::clearChildStopState(
    CHILD_STOP_STATE_e i_flag
) {
    m_childStopState &= ~i_flag;
}
