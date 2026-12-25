#pragma once

#include "binary_search_tree.hpp"


template <typename TKey, typename TValue>
class RedBlackTree : public BinarySearchTree<TKey, TValue> {
    private:
        using Base = BinarySearchTree<TKey, TValue>;
        using Node = typename Base::Node;
        using Base::root_;
        using Base::size_;
        using Base::less;
        using Base::equal_keys;
        using Base::update_height;
        using Base::min_node;
        using Base::find;

        struct RBNode : Node {
            bool red_;
            RBNode(const TKey& key, const TValue& value,
                bool red = true)
                : Node(key, value), red_(red) {}
        };

        bool& color(Node* node) const {
            return static_cast<RBNode*>(node)->red_;
        }
        bool is_red(const Node* node) const {
            return node != nullptr && static_cast<const RBNode*>(node)->red_;
        }
        Node* clone_rb(const Node* source) const {
            if (source == nullptr) return nullptr;
            Node* copy = new RBNode(source->key_, source->value_, is_red(source));
            copy->height_ = source->height_;
            try {
                copy->left_ = clone_rb(source->left_);
                copy->right_ = clone_rb(source->right_);
            } catch (...) {
                this->destroy(copy);
                throw;
            }
            return copy;
        }
        Node* rotate_left(Node* node) {
            Node* pivot = node->right_;
            node->right_ = pivot->left_;
            pivot->left_ = node;
            color(pivot) = color(node);
            color(node) = true;
            update_height(node);
            update_height(pivot);
            return pivot;
        }
        Node* rotate_right(Node* node) {
            Node* pivot = node->left_;
            node->left_ = pivot->right_;
            pivot->right_ = node;
            color(pivot) = color(node);
            color(node) = true;
            update_height(node);
            update_height(pivot);
            return pivot;
        }
        void flip_colors(Node* node) {
            color(node) = !color(node);
            color(node->left_) = !color(node->left_);
            color(node->right_) = !color(node->right_);
        }
        Node* move_red_left(Node* node) {
            flip_colors(node);
            if (is_red(node->right_->left_)) {
                node->right_ = rotate_right(node->right_);
                node = rotate_left(node);
                flip_colors(node);
            }
            return node;
        }
        Node* move_red_right(Node* node) {
            flip_colors(node);
            if (is_red(node->left_->left_)) {
                node = rotate_right(node);
                flip_colors(node);
            }
            return node;
        }
        Node* fix_up(Node* node) {
            if (is_red(node->right_) && !is_red(node->left_)) node = rotate_left(node);
            if (is_red(node->left_) && is_red(node->left_->left_)) node = rotate_right(node);
            if (is_red(node->left_) && is_red(node->right_)) flip_colors(node);
            update_height(node);
            return node;
        }
        Node* rb_insert(Node* node, const TKey& key, const TValue& value, bool& inserted) {
            if (node == nullptr) {
                inserted = true;
                return new RBNode(key, value, true);
            }
            if (less(key, node->key_)) {
                node->left_ = rb_insert(node->left_, key, value, inserted);
            } else if (less(node->key_, key)) {
                node->right_ = rb_insert(node->right_, key, value, inserted);
            } else {
                return node;
            }
            return fix_up(node);
        }
        Node* rb_detach_min(Node* node) {
            if (node->left_ == nullptr) return nullptr;
            if (!is_red(node->left_) && !is_red(node->left_->left_)) node = move_red_left(node);
            node->left_ = rb_detach_min(node->left_);
            return fix_up(node);
        }
        Node* rb_remove(Node* node, const TKey& key) {
            if (less(key, node->key_)) {
                if (!is_red(node->left_) && !is_red(node->left_->left_)) node = move_red_left(node);
                node->left_ = rb_remove(node->left_, key);
            } else {
                if (is_red(node->left_)) node = rotate_right(node);
                if (equal_keys(key, node->key_) && node->right_ == nullptr) {
                    delete node;
                    return nullptr;
                }
                if (!is_red(node->right_) && !is_red(node->right_->left_)) node = move_red_right(node);
                if (equal_keys(key, node->key_)) {
                    Node* successor = min_node(node->right_);
                    Node* new_right = rb_detach_min(node->right_);
                    successor->left_ = node->left_;
                    successor->right_ = new_right;
                    color(successor) = color(node);
                    delete node;
                    node = successor;
                } else {
                    node->right_ = rb_remove(node->right_, key);
                }
            }
            return fix_up(node);
        }
        int check_red_black(const Node* node) const {
            if (node == nullptr) return 1;
            if (is_red(node->right_)) return -1;
            if (is_red(node) && is_red(node->left_)) return -1;
            int left = check_red_black(node->left_);
            int right = check_red_black(node->right_);
            if (left == -1 || right == -1 || left != right) return -1;
            return left + (is_red(node) ? 0 : 1);
        }
    public:
        RedBlackTree() : Base() {}
        RedBlackTree(const RedBlackTree& tree) : Base() {
            root_ = clone_rb(tree.root_);
            size_ = tree.size_;
        }

        explicit RedBlackTree(const BinarySearchTree<TKey, TValue>& tree) : Base() {
            auto insert_pair = [&](const TKey& key, const TValue& value) { this->Insert(key, value); };
            tree.Traverse(TraversalOrder::LeftRootRight, insert_pair);
        }
        RedBlackTree& operator=(const RedBlackTree& tree) {
            if (this != &tree) {
                RedBlackTree copy(tree);
                this->swap(copy);
            }
            return *this;
        }

        bool Insert(const TKey& key, const TValue& value) override {
            bool inserted = false;
            root_ = rb_insert(root_, key, value, inserted);
            color(root_) = false;
            if (inserted) size_++;
            return inserted;
        }
        bool Remove(const TKey& key) override {
            if (find(root_, key) == nullptr) return false;
            if (!is_red(root_->left_) && !is_red(root_->right_)) color(root_) = true;
            root_ = rb_remove(root_, key);
            if (root_ != nullptr) color(root_) = false;
            size_--;
            return true;
        }
        bool IsRedBlack() const {
            return !is_red(root_) && check_red_black(root_) != -1;
        }

        template <typename R, typename F>
        RedBlackTree<TKey, R> Map(F func) const {
            return this->template map_to<RedBlackTree<TKey, R>>(func);
        }
        template <typename Predicate>
        RedBlackTree<TKey, TValue> Where(Predicate predicate) const {
            return this->template where_to<RedBlackTree<TKey, TValue>>(predicate);
        }
        RedBlackTree<TKey, TValue> GetSubtree(const TKey& key) const {
            Node* node = find(root_, key);
            if (node == nullptr) {
                throw InvalidArgumentError("key is not found");
            }
            RedBlackTree<TKey, TValue> result;
            auto visitor = [&](const TKey& current_key, const TValue& value) {
                result.Insert(current_key, value);
            };
            this->traverse(node, TraversalOrder::RootLeftRight, visitor);
            return result;
        }
};