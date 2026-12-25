#pragma once

#include <stdexcept>
#include "rb_tree_dictionary.hpp"

template <typename TKey, typename TValue>
void RBTreeDictionary<TKey, TValue>::Add(const TKey& key, const TValue& value) {
    if (!tree_.Insert(key, value)) {
        throw std::invalid_argument("Key already exists");
    }
}

template <typename TKey, typename TValue>
TValue* RBTreeDictionary<TKey, TValue>::Find(const TKey& key) {
    return tree_.Find(key);
}

template <typename TKey, typename TValue>
void RBTreeDictionary<TKey, TValue>::Set(const TKey& key, const TValue& value) {
    TValue* found = Find(key);
    if (found == nullptr) {
        throw std::out_of_range("Key not found");
    }
    *found = value;
}

template <typename TKey, typename TValue>
bool RBTreeDictionary<TKey, TValue>::Contains(const TKey& key) const {
    return tree_.Contains(key);
}

template <typename TKey, typename TValue>
size_t RBTreeDictionary<TKey, TValue>::GetCount() const {
    return tree_.GetCount();
}

template <typename TKey, typename TValue>
void RBTreeDictionary<TKey, TValue>::Clear() {
    tree_.Clear();
}

template <typename TKey, typename TValue>
std::string RBTreeDictionary<TKey, TValue>::GetName() const {
    return "RBTreeDictionary";
}

template <typename TKey, typename TValue>
size_t RBTreeDictionary<TKey, TValue>::GetHeight() const {
    return tree_.GetHeight();
}
