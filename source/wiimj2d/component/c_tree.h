#pragma once

/**
 * A tree node. See cTreeMg_c.
 * The tree is represented as a doubly-linked LCRS tree.
 */
class cTreeNd_c {
    SIZE_ASSERT(0x10);

public:
    /**
     * Constructs a new tree node.
     */
    cTreeNd_c();

    /**
     * Gets the next node in preorder traversal order.
     */
    cTreeNd_c* getTreeNext() const;

    /**
     * Gets the next node in preorder traversal order, excluding the node's children.
     */
    cTreeNd_c* getTreeNextNotChild() const;

    cTreeNd_c* getParent() const { return m_parent; }

    cTreeNd_c* getChild() const { return m_child; }

    cTreeNd_c* getBrPrev() const { return m_brPrev; }

    cTreeNd_c* getBrNext() const { return m_brNext; }

protected:
    /**
     * Clears all fields.
     */
    void forcedClear();

    /* 0x00 */ cTreeNd_c* m_parent; // Parent node.
    /* 0x04 */ cTreeNd_c* m_child;  // Child node.
    /* 0x08 */ cTreeNd_c* m_brPrev; // Previous sibling node.
    /* 0x0C */ cTreeNd_c* m_brNext; // Next sibling node.

    friend class cTreeMg_c;
};

/**
 * A tree container. See cTreeNd_c.
 */
class cTreeMg_c {
    SIZE_ASSERT(0x4);

public:
    /**
     * Adds a node to the tree, either to the root node or to a specified parent node.
     *
     * @param i_Node The node to add.
     * @param i_Parent The parent node to attach it to, or @p nullptr to attach it to the tree root.
     * @return If the operation was successful.
     */
    bool addTreeNode(cTreeNd_c* i_Node, cTreeNd_c* i_Parent);

    /**
     * Removes a node from the tree.
     *
     * @param i_Node The node to remove.
     * @return If the operation was successful.
     */
    /* 0x80161760 */ bool removeTreeNode(cTreeNd_c* i_Node);

    constexpr cTreeNd_c* getRootNode() const { return m_rootNode; }

protected:
    /* 0x0 */ cTreeNd_c* m_rootNode = nullptr; // Root node of the tree.
};
