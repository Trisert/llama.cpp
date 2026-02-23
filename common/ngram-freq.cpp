#include "ngram-freq.h"

//
// common_ngram_freq
//

static inline size_t next_pow2(size_t x) {
    x--;
    x |= x >> 1;
    x |= x >> 2;
    x |= x >> 4;
    x |= x >> 8;
    x |= x >> 16;
    x |= x >> 32;
    return x + 1;
}

static inline uint64_t xorshift64(uint64_t & state) {
    state ^= state >> 12;
    state ^= state << 25;
    state ^= state >> 27;
    return state * 0x2545F4914F6CDD1DULL;
}

common_ngram_freq::common_ngram_freq(uint16_t n, size_t size) : n(n), used(0), mask(0), rng_state(0) {
    size = next_pow2(size);
    entries.resize(size);
    mask = size - 1;
    rng_state = 0x123456789ABCDEF0ULL;
    reset();
}

size_t common_ngram_freq::idx(const int32_t * tokens) const {
    size_t res = 0;

    for (size_t i = 0; i < n; ++i) {
        res = res*6364136223846793005ULL + tokens[i];
    }

    return res & mask;
}

void common_ngram_freq::add(const int32_t * tokens, uint32_t count) {
    const size_t i = idx(tokens);

    if (entries[i].token == EMPTY) {
        entries[i] = {tokens[n], count};
        used++;
    } else if (entries[i].token == tokens[n]) {
        entries[i].count += count;
    } else {
        if ((xorshift64(rng_state) & 127) == 0) {
            entries[i] = {tokens[n], 1};
        }
    }
}

int32_t common_ngram_freq::get(const int32_t * tokens) const {
    const size_t i = idx(tokens);

    return entries[i].token;
}

void common_ngram_freq::reset() {
    for (auto & e : entries) {
        e.token = EMPTY;
        e.count = 0;
    }
    used = 0;
}

size_t common_ngram_freq::get_n() const {
    return n;
}

size_t common_ngram_freq::get_used() const {
    return used;
}

size_t common_ngram_freq::size() const {
    return entries.size();
}

size_t common_ngram_freq::size_bytes() const {
    return entries.size() * sizeof(entries[0]);
}
