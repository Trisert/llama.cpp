#pragma once

#include <cstdint>
#include <vector>
#include <cstddef>

//
// common_ngram_freq
// Frequency-based n-gram hasher for speculative decoding
//

struct common_ngram_freq {
    struct entry_t {
        int32_t token;
        uint32_t count;
    };

    static constexpr int32_t EMPTY = -1;

    common_ngram_freq(uint16_t n, size_t size);

    size_t  idx(const int32_t * tokens) const;
    void    add(const int32_t * tokens, uint32_t count = 1);
    int32_t get(const int32_t * tokens) const;

    void reset();

    size_t get_n()    const;
    size_t get_used() const;

    size_t size()       const;
    size_t size_bytes() const;

private:
    uint16_t n;

    size_t used;
    size_t mask;
    mutable uint64_t rng_state;

    std::vector<entry_t> entries;
};
