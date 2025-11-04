#include <algorithm>
#include <memory>
#include <limits>
#include <stdexcept>

template <typename T>
class MyVector
{
private:
    // === MEMBER VARIABLES ===
    T *data_begin;
    T *data_end;
    size_t capacity_;

public:
    // === TYPE ALIASES ===
    using iterator = T *;
    using const_iterator = const T *;
    using reverse_iterator = std::reverse_iterator<T *>;
    using const_reverse_iterator = std::reverse_iterator<const T *>;

    // === CONSTRUCTORS & DESTRUCTOR ===
    MyVector()
        : data_begin(nullptr), data_end(nullptr), capacity_(0)
    {
    }

    explicit MyVector(size_t n)
        : capacity_(n)
    {
        data_begin = new T[n];
        data_end = data_begin + n;
    }

    MyVector(size_t n, const T &value)
        : capacity_(n)
    {
        data_begin = new T[n];
        for (size_t i = 0; i < n; i++)
        {
            data_begin[i] = value;
        }
        data_end = data_begin + n;
    }

    MyVector(std::initializer_list<T> init_list)
        : capacity_(init_list.size())
    {
        data_begin = new T[capacity_];
        std::copy(init_list.begin(), init_list.end(), data_begin);
        data_end = data_begin + capacity_;
    }

    MyVector(const MyVector &other)
        : capacity_(other.capacity_)
    {
        data_begin = new T[capacity_];
        size_t other_size = other.data_end - other.data_begin;
        for (size_t i = 0; i < other_size; ++i)
        {
            data_begin[i] = other.data_begin[i];
        }
        data_end = data_begin + other_size;
    }

    MyVector(MyVector &&other) noexcept
        : data_begin(other.data_begin), data_end(other.data_end), capacity_(other.capacity_)
    {
        other.capacity_ = 0;
        other.data_begin = nullptr;
        other.data_end = nullptr;
    }

    ~MyVector()
    {
        delete[] data_begin;
        data_begin = nullptr;
        data_end = nullptr;
        capacity_ = 0;
    }

    // === ASSIGNMENT OPERATORS ===
    MyVector &operator=(const MyVector &other)
    {
        if (this != &other)
        {
            T *new_begin = new T[other.capacity_];
            size_t other_size = other.data_end - other.data_begin;
            for (size_t i = 0; i < other_size; ++i)
            {
                new_begin[i] = other.data_begin[i];
            }
            capacity_ = other.capacity_;
            delete[] data_begin;
            data_begin = new_begin;
            data_end = data_begin + other_size;
        }
        return *this;
    }

    MyVector &operator=(MyVector &&other) noexcept
    {
        if (this != &other)
        {
            delete[] data_begin;
            capacity_ = other.capacity_;
            data_begin = other.data_begin;
            data_end = other.data_end;
            other.capacity_ = 0;
            other.data_begin = nullptr;
            other.data_end = nullptr;
        }
        return *this;
    }

    // === ELEMENT ACCESS ===
    T &operator[](size_t index)
    {
        return *(data_begin + index);
    }

    const T &operator[](size_t index) const
    {
        return *(data_begin + index);
    }

    T &at(size_t index)
    {
        if (index >= size())
        {
            throw std::out_of_range("MyVector::at - index out of range");
        }
        return *(data_begin + index);
    }

    const T &at(size_t index) const
    {
        if (index >= size())
        {
            throw std::out_of_range("MyVector::at - index out of range");
        }
        return *(data_begin + index);
    }

    T &front()
    {
        return *data_begin;
    }

    const T &front() const
    {
        return *data_begin;
    }

    T &back()
    {
        return *(data_end - 1);
    }

    const T &back() const
    {
        return *(data_end - 1);
    }

    T *data()
    {
        return data_begin;
    }

    const T *data() const
    {
        return data_begin;
    }

    // === ITERATORS ===
    iterator begin()
    {
        return data_begin;
    }

    const_iterator begin() const
    {
        return data_begin;
    }

    iterator end()
    {
        return data_end;
    }

    const_iterator end() const
    {
        return data_end;
    }

    const_iterator cbegin() const
    {
        return data_begin;
    }

    const_iterator cend() const
    {
        return data_end;
    }

    reverse_iterator rbegin()
    {
        return reverse_iterator(data_end);
    }

    const_reverse_iterator rbegin() const
    {
        return const_reverse_iterator(data_end);
    }

    reverse_iterator rend()
    {
        return reverse_iterator(data_begin);
    }

    const_reverse_iterator rend() const
    {
        return const_reverse_iterator(data_begin);
    }

    const_reverse_iterator crbegin() const
    {
        return rbegin();
    }

    const_reverse_iterator crend() const
    {
        return rend();
    }

    // === CAPACITY ===
    size_t size() const
    {
        return data_end - data_begin;
    }

    size_t capacity() const
    {
        return capacity_;
    }

    bool empty() const
    {
        return data_begin == data_end;
    }

    size_t max_size() const noexcept
    {
        return std::numeric_limits<size_t>::max() / sizeof(T);
    }

    // === MODIFIERS - MEMORY MANAGEMENT ===
    void reserve(size_t new_capacity)
    {
        if (new_capacity <= capacity_)
            return;
        if (new_capacity > max_size())
        {
            throw std::length_error("MyVector::reserve - requested capacity exceeds max_size");
        }

        std::unique_ptr<T[]> temp(new T[new_capacity]);
        size_t currSize = size();
        for (size_t i = 0; i < currSize; i++)
        {
            temp[i] = data_begin[i];
        }
        delete[] data_begin;
        data_begin = temp.release();
        data_end = data_begin + currSize;
        capacity_ = new_capacity;
    }

    void shrink_to_fit()
    {
        size_t currSize = size();
        if (capacity_ <= currSize)
            return;

        if (currSize == 0)
        {
            delete[] data_begin;
            data_begin = nullptr;
            data_end = nullptr;
            capacity_ = 0;
            return;
        }

        std::unique_ptr<T[]> temp(new T[currSize]);
        std::copy(data_begin, data_end, temp.get());
        delete[] data_begin;
        data_begin = temp.release();
        data_end = data_begin + currSize;
        capacity_ = currSize;
    }

    // === MODIFIERS - SIZE MANAGEMENT ===
    void resize(size_t new_size)
    {
        size_t old_size = size();
        if (new_size > old_size)
        {
            if (new_size > capacity_)
            {
                size_t new_cap = std::max(new_size, capacity_ * 2);
                reserve(new_cap);
            }
            data_end = data_begin + new_size;
        }
        else if (new_size < old_size)
        {
            data_end = data_begin + new_size;
        }
    }

    void resize(size_t new_size, const T &value)
    {
        size_t old_size = size();
        if (new_size > old_size)
        {
            if (new_size > capacity_)
            {
                size_t new_cap = std::max(new_size, capacity_ * 2);
                reserve(new_cap);
            }
            for (size_t i = old_size; i < new_size; i++)
            {
                data_begin[i] = value;
            }
            data_end = data_begin + new_size;
        }
        else if (new_size < old_size)
        {
            data_end = data_begin + new_size;
        }
    }

    void clear() noexcept
    {
        data_end = data_begin;
    }

    // === MODIFIERS - ELEMENT OPERATIONS ===
    void push_back(const T &value)
    {
        if (size() >= capacity_)
        {
            size_t new_cap = std::max(size() + 1, capacity_ * 2);
            reserve(new_cap);
        }
        *data_end = value;
        data_end++;
    }

    void push_back(T &&value)
    {
        if (size() >= capacity_)
        {
            size_t new_cap = std::max(size() + 1, capacity_ * 2);
            reserve(new_cap);
        }
        *data_end = std::move(value);
        data_end++;
    }

    void pop_back()
    {
        if (!empty())
        {
            data_end--;
        }
    }

    iterator insert(const_iterator pos, const T &value)
    {
        size_t currSize = size();
        size_t index = pos - data_begin;

        if (currSize >= capacity_)
        {
            size_t new_cap = std::max(currSize + 1, capacity_ * 2);
            reserve(new_cap);
        }

        T *insertion_point = data_begin + index;
        for (T *i = data_end; i > insertion_point; --i)
        {
            *i = std::move(*(i - 1));
        }

        *insertion_point = value;
        data_end++;
        return insertion_point;
    }

    template <typename... Args>
    iterator emplace(const_iterator pos, Args &&...args)
    {
        size_t index = pos - data_begin;
        if (size() >= capacity_)
        {
            reserve(std::max(size() + 1, capacity_ * 2));
        }

        T *insertion_point = data_begin + index;
        for (T *i = data_end; i > insertion_point; --i)
        {
            *i = std::move(*(i - 1));
        }

        new (insertion_point) T(std::forward<Args>(args)...);
        data_end++;
        return insertion_point;
    }

    template <typename... Args>
    void emplace_back(Args &&...args)
    {
        if (size() >= capacity_)
        {
            size_t new_cap = (capacity_ == 0) ? 1 : std::max(size() + 1, capacity_ * 2);
            reserve(new_cap);
        }
        new (data_end) T(std::forward<Args>(args)...);
        data_end++;
    }

    void swap(MyVector &other) noexcept
    {
        std::swap(data_begin, other.data_begin);
        std::swap(data_end, other.data_end);
        std::swap(capacity_, other.capacity_);
    }

    // === COMPARISON OPERATORS ===
    bool operator==(const MyVector &other) const
    {
        size_t currSize = size();
        if (currSize != other.size())
            return false;
        for (size_t i = 0; i < currSize; i++)
        {
            if (data_begin[i] != other[i])
                return false;
        }
        return true;
    }

    bool operator!=(const MyVector &other) const
    {
        return !(*this == other);
    }

    bool operator<(const MyVector &other) const
    {
        size_t currSize = size();
        size_t minSize = std::min(currSize, other.size());
        for (size_t i = 0; i < minSize; i++)
        {
            if (data_begin[i] > other[i])
                return false;
            else if (data_begin[i] < other[i])
                return true;
        }
        if (currSize < other.size())
            return true;
        else if (currSize > other.size())
            return false;
        return false;
    }

    bool operator<=(const MyVector &other) const
    {
        return (*this < other) || (*this == other);
    }

    bool operator>(const MyVector &other) const
    {
        return other < *this;
    }

    bool operator>=(const MyVector &other) const
    {
        return (*this > other) || (*this == other);
    }

    // === ALLOCATOR ===
    std::allocator<T> get_allocator() const noexcept
    {
        return std::allocator<T>();
    }
};