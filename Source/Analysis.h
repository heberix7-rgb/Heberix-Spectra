#pragma once
#include <array>
#include <atomic>
#include <algorithm>
#include <cmath>
#include <cstddef>

// Single-producer/single-consumer sample ring. Producer: audio thread; consumer: GUI timer.
// If consumer falls behind, newest samples are retained; no allocations or locks in audio callback.
namespace spectra {
constexpr size_t capacity = 1u << 17;
class Ring {
public:
    void push(float v) noexcept {
        const auto w = write.load(std::memory_order_relaxed);
        samples[w % capacity] = v;
        write.store(w + 1, std::memory_order_release);
    }
    size_t pop(float* dest, size_t count) noexcept {
        auto r = read;
        const auto w = write.load(std::memory_order_acquire);
        if (w - r > capacity) r = w - capacity;
        const auto n = std::min(count, w - r);
        for (size_t i = 0; i < n; ++i) dest[i] = samples[(r + i) % capacity];
        read = r + n;
        return n;
    }
private:
    std::array<float, capacity> samples{};
    std::atomic<size_t> write{0};
    size_t read = 0;
};
inline double rms(const float* x, size_t n) noexcept {
    if (!n) return 0;
    double sum = 0;
    for (size_t i = 0; i < n; ++i) sum += double(x[i]) * x[i];
    return std::sqrt(sum / double(n));
}
inline double correlation(const float* l, const float* r, size_t n) noexcept {
    double xy=0, xx=0, yy=0;
    for(size_t i=0;i<n;++i){xy+=double(l[i])*r[i];xx+=double(l[i])*l[i];yy+=double(r[i])*r[i];}
    const auto denom=std::sqrt(xx*yy);
    return denom > 1e-18 ? std::clamp(xy/denom,-1.0,1.0) : 0.0;
}
}
