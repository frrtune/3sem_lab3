#pragma once
#include <stddef.h>

#include "../sequence/sequence.hpp"
#include "../dynamic_array/dynamic_array.hpp"

template <typename T> class ArraySequence : public Sequence <T> {
    private:
        DynamicArray<T> buff;
        size_t size;
        ArraySequence(const DynamicArray<T>& arr, size_t param_size) : buff(arr), size(param_size) {}
        size_t calculate_capacity(size_t current_capacity, size_t new_size) const {
            if (current_capacity >= new_size) return current_capacity;
            size_t new_capacity = 1;
            if (current_capacity != 0) {
                new_capacity = current_capacity;
            }
            while (new_capacity < new_size) {
                new_capacity *= 2;
            }
            return new_capacity;
        }
        DynamicArray<T> make_buff(const DynamicArray<T>& arr, size_t current_capacity, size_t new_size) const {
            if (current_capacity >= new_size) return arr;
            size_t new_capacity = calculate_capacity(current_capacity, new_size);
            DynamicArray<T> new_buff{arr};
            new_buff.Resize(new_capacity);
            return new_buff;
        }

    public:
        ArraySequence() : buff(), size(0) {}
        ArraySequence(const T* items, size_t count) : buff(count), size(count){
            for (size_t i = 0; i < count; i++) {
               buff.Set(i, items[i]);
            }
        }
        ArraySequence (const ArraySequence<T>& arr) : buff(arr.buff), size(arr.size) {};
        ArraySequence<T>& operator=(const ArraySequence<T>& arr) {
            if (this != &arr) {
                buff = arr.buff;
                size = arr.size;
            }
            return *this;
        }
        T GetFirst() const override {
            if (size == 0) {
                throw EmptyBufferError("buffer is empty");   
            }
            return buff.Get(0);
        };
        T GetLast() const override {
            if (size == 0) {
                throw EmptyBufferError("buffer is empty");   
            }
            return buff.Get(size - 1);
        };
        T Get(size_t index) const override {
            if (index >= size) {
                throw RangeError(index, size);   
            }
            return buff.Get(index);
        };
        const T& GetRef(size_t index) const {
            if (index >= size) throw RangeError(index, size);
            return buff.GetRef(index);
        }
        T& GetRef(size_t index) {
            if (index >= size) {
                throw RangeError(index, size);
            }

            return buff.GetRef(index);
        }
        ArraySequence<T>* GetSubsequence(size_t start_index, size_t end_index) const override {
            if (start_index >= size) {
                throw RangeError(start_index, size);   
            }
            if (end_index >= size) {
                throw RangeError(end_index, size);
            }
            if (start_index > end_index) {
                throw InvalidArgumentError("start index must be less than end index");
            }
            size_t new_size = end_index - start_index + 1;
            DynamicArray<T> new_buff(new_size);
            for (size_t i = start_index; i <= end_index; i++) {
                new_buff.Set(i - start_index, buff.Get(i));
            }
            return new ArraySequence<T>(new_buff, new_size);
        };
        size_t GetLength() const override {
            return size;
        };
        ArraySequence<T>* Append(const T& item) const override {
            size_t new_size = size + 1;
            DynamicArray<T> new_buff = make_buff(buff, buff.GetLength(), new_size);
            new_buff.Set(size, item);
            return new ArraySequence<T>(new_buff, new_size);
        };
        Sequence<T>* Prepend(const T& item) const override {
            size_t new_size = size + 1;
            DynamicArray<T> new_buff = make_buff(buff, buff.GetLength(), new_size);
            for (size_t i = size; i > 0; i--) {
                new_buff.Set(i, buff.Get(i - 1));
            }
            new_buff.Set(0, item);
            return new ArraySequence<T>(new_buff, new_size);
        };
        ArraySequence<T>* InsertAt(const T& item, size_t index) const override {
            if (index > size) {
                throw RangeError(index, size);
            }
            size_t new_size = size + 1;
            DynamicArray<T> new_buff = make_buff(buff, buff.GetLength(), new_size);
             for (size_t i = size; i > index; i--) {
                new_buff.Set(i, buff.Get(i - 1));
            }
            new_buff.Set(index, item);
            return new ArraySequence<T>(new_buff, new_size);
        };
        ArraySequence<T>* Concat(Sequence<T>* list) const override {
            if (list == nullptr) {
                throw InvalidArgumentError("argument is nullptr");
            }
            size_t old_length = list->GetLength();
            size_t new_size = size + old_length;
            DynamicArray<T> new_buff = make_buff(buff, buff.GetLength(), new_size);
            for (size_t i = 0; i < old_length; i++) {
                new_buff.Set(i + size, list->Get(i));
            }
            return new ArraySequence<T>(new_buff, new_size);
        };
        void PopBack() {
            if (size == 0) throw EmptyBufferError("buffer is empty");
            buff.Set(size - 1, T{});
            --size;
        }
        void PushBack(const T& item) {
            if (size == buff.GetLength()) {
                // item может ссылаться на элемент старого буфера.
                T copy = item;
                buff.Resize(calculate_capacity(buff.GetLength(), size + 1));
                buff.Set(size, copy);
            } else {
                buff.Set(size, item);
            }
            ++size;
        }
        void Set(size_t index, const T& value) {
            if (index >= size) throw RangeError(index, size);
            buff.Set(index, value);
        }
};
