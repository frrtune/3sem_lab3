#pragma once


#include <cstddef>


enum TraversalOrder {
    RootLeftRight,
    RootRightLeft,
    LeftRightRoot,
    LeftRootRight,
    RightLeftRoot,
    RightRootLeft
};

template <typename TKey, typename TValue>
struct TreeNode {
    TKey key_;
    TValue value_;
    TreeNode* left_;
    TreeNode* right_;
    size_t height_;

    TreeNode(const TKey& key, const TValue& value)
        : key_(key),
          value_(value),
          left_(nullptr),
          right_(nullptr),
          height_(1) {}

    virtual ~TreeNode() = default;
};
