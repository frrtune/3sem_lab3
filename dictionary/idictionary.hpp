#pragma once

#include <cstddef>
#include <string>

template <typename TKey, typename TValue>
class IDictionary {
public:
    virtual ~IDictionary() = default;
    virtual void Add(const TKey& key, const TValue& value) = 0;
    virtual TValue* Find(const TKey& key) = 0;
    virtual void Set(const TKey& key, const TValue& value) = 0;
    virtual bool Contains(const TKey& key) const = 0;
    virtual size_t GetCount() const = 0;
    virtual void Clear() = 0;
    virtual std::string GetName() const = 0;
};