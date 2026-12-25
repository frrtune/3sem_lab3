#pragma once

#include "idictionary.hpp"
#include "../BST/binary_tree/rb_tree.hpp"

#include <string>

template <typename TKey, typename TValue>
class RBTreeDictionary : public IDictionary<TKey, TValue> {
private:
    RedBlackTree<TKey, TValue> tree_;
public:
    void Add(const TKey& key, const TValue& value) override;
    TValue* Find(const TKey& key) override;
    void Set(const TKey& key, const TValue& value) override;
    bool Contains(const TKey& key) const override;
    size_t GetCount() const override;
    void Clear() override;
    std::string GetName() const override;

    size_t GetHeight() const;
};

#include "rb_tree_dictionary.tpp"