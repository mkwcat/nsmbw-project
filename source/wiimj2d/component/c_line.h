#pragma once

/**
 * A doubly-linked list node. See cLineMg_c.
 */
class cLineNd_c {
    SIZE_ASSERT(0x8);

public:
    cLineNd_c* getPrev() const { return mPrev; }

    cLineNd_c* getNext() const { return mNext; }

protected:
    /* 0x0 */ cLineNd_c* mPrev = nullptr; /// The previous node
    /* 0x4 */ cLineNd_c* mNext = nullptr; /// The next node

    friend class cLineMg_c;
};

/**
 * A doubly-linked list container. See cLineNd_c.
 */
class cLineMg_c {
    SIZE_ASSERT(0x8);

public:
    /**
     * Inserts a node after the given previous node.
     *
     * @param i_add The node to insert.
     * @param i_prev The node to insert it after, or @p nullptr to insert it at the beginning.
     * @return If the operation was successful.
     */
    bool insertLineNode(cLineNd_c* i_add, cLineNd_c* i_prev);

    /**
     * Removes a node from the line.
     *
     * @param i_remove The node to remove.
     * @return If the operation was successful.
     */
    /* 0x801610A0 */ bool removeLineNode(cLineNd_c* i_remove);

    /**
     * Adds a node to the end of the line.
     *
     * @param i_add The node to append.
     * @return If the operation was successful.
     */
    bool addLastLineNode(cLineNd_c* i_add);

    /**
     * Adds a node to the beginning of the line.
     *
     * @param i_add The node to prepend.
     * @return If the operation was successful.
     */
    bool addTopLineNode(cLineNd_c* i_add);

    cLineNd_c* getFirst() const { return mTop; }

    cLineNd_c* getLast() const { return mLast; }

protected:
    /* 0x0 */ cLineNd_c* mTop  = nullptr; /// The first node in the line
    /* 0x4 */ cLineNd_c* mLast = nullptr; /// The last node in the line
};
