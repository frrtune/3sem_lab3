#pragma once

#include "../../containers/array_sequence/array_sequence.hpp"

#include "tree_node.hpp"
#include "../../containers/exceptions/exceptions.hpp"

template <typename TKey, typename TValue>
class TreeEnumerator {
private:
    using Node = TreeNode<TKey, TValue>;

    struct Frame {
        const Node* node;
        size_t step;
    };

    const Node* root_;
    const Node* current_;
    size_t size_;
    size_t position_;
    TraversalOrder order_;
    ArraySequence<Frame> stack_;

    bool is_inside() const {
        return current_ != nullptr;
    }

    void start() {
        stack_ = ArraySequence<Frame>();
        current_ = nullptr;
        position_ = 0;
        if (root_ != nullptr) {
            stack_.PushBack({root_, 0});
        }
    }

public:
    TreeEnumerator(const Node* root, size_t size, TraversalOrder order) : root_(root), current_(nullptr),
        size_(size), position_(0), order_(order) {
            start();
        }

    bool HasNext() const {
        return position_ < size_;
    }

    bool Next() {
        if (!HasNext()) {
            current_ = nullptr;
            position_ = size_ + 1;
            return false;
        }
        const size_t actions[6][3] = {
            {0, 1, 2},
            {0, 2, 1},
            {1, 2, 0},
            {1, 0, 2},
            {2, 1, 0},
            {2, 0, 1}
        };
        while (stack_.GetLength() > 0) {
            Frame& frame = stack_.GetRef(stack_.GetLength() - 1);
            if (frame.step == 3) {
                stack_.PopBack();
                continue;
            }
            const Node* node = frame.node;
            size_t action = actions[order_][frame.step++];
            if (action == 0) {
                current_ = node;
                ++position_;
                return true;
            }
            const Node* child = action == 1 ? node->left_ : node->right_;
            if (child != nullptr) {
                stack_.PushBack({child, 0});
            }
        }
        current_ = nullptr;
        position_ = size_ + 1;
        return false;
    }

    const TKey& GetCurrentKey() const {
        if (!is_inside()) {
            throw RangeError(position_, size_);
        }
        return current_->key_;
    }

    const TValue& GetCurrentValue() const {
        if (!is_inside()) {
            throw RangeError(position_, size_);
        }
        return current_->value_;
    }

    bool TryGetCurrent(TKey& key, TValue& value) const {
        if (!is_inside()) {
            return false;
        }
        key = current_->key_;
        value = current_->value_;
        return true;
    }

    void Reset() {
        start();
    }
};
