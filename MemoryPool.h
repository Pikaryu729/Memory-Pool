//
// Created by ryush on 1/18/2026.
//

#ifndef UNTITLED_MEMORYPOOL_H
#define UNTITLED_MEMORYPOOL_H
#include <cstddef>
#include <memory>

template <size_t N>
concept PositiveSize = N > 0;

template <typename T, size_t N>
requires PositiveSize<N>
class MemoryPool {
public:
    MemoryPool():
    m_memory{std::make_unique<std::byte[]>(sizeof(Chunk) * N)},
    m_freeList{reinterpret_cast<Chunk*>(m_memory.get())} {
        m_freeList = reinterpret_cast<Chunk*>(m_memory.get());
        Chunk* current {m_freeList};

        for (size_t i {0}; i < N; ++i) {
            current->next = current + 1;
            current = current->next;
        }
        current->next = nullptr;
    }

    MemoryPool(const MemoryPool&) = delete;
    MemoryPool& operator=(const MemoryPool&) = delete;

    MemoryPool(MemoryPool&& other) noexcept:
    m_memory{std::move(other.m_memory)},
    m_freeList{other.m_freeList} {
        other.m_freeList = nullptr;
    }

    MemoryPool& operator=(MemoryPool&& other) noexcept{
        if (this != &other) {
            m_memory = std::move(other.m_memory);
            m_freeList =  other.m_freeList;
            other.m_freeList = nullptr;
        }
        return *this;
    }

    T* allocate() {
        if (!m_freeList) {
            throw std::bad_alloc();
        }

        Chunk* chunk {m_freeList};
        m_freeList = chunk->next;

        return reinterpret_cast<T*>(chunk);
    }

    void deallocate(T* ptr) {
        if (!ptr) {
            return;
        }
        Chunk* chunk {reinterpret_cast<Chunk*>(ptr)};

        chunk->next = m_freeList;
        m_freeList = chunk;
    }

    template <typename... Args>
    T* construct(Args&&... args) {
        T* ptr {allocate()};
        try {
            new (ptr) T(std::forward<Args>(args)...);
            return ptr;
        } catch (...) {
            deallocate(ptr);
            throw;
        }
    }

    static constexpr size_t capacity() {
        return N;
    }

    bool owns(T* ptr) const {
        const auto p {reinterpret_cast<std::byte*>(ptr)};
        const auto start {m_memory.get()};
        const auto end {start + (N * sizeof(Chunk))};
        return p >= start && p < end;
    }

private:
    union Chunk {
        T data;
        Chunk* next;

        Chunk() {};
        ~Chunk() {};
    };

    std::unique_ptr<std::byte[]> m_memory;
    Chunk* m_freeList;
};


#endif //UNTITLED_MEMORYPOOL_H