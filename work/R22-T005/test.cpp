#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

#include "../../math/integral_approximation2.cpp"

namespace {

struct DrawSequence {
    explicit DrawSequence(std::vector<double> values)
        : values(std::move(values)) {}

    double next() {
        assert(index < values.size());
        return values[index++];
    }

    std::vector<double> values;
    std::size_t index = 0;
};

}  // namespace

int main() {
    using math::monte_carlo::Function;
    using math::monte_carlo::generate_samples;

    // This normalized uniform target is supported on [0, 1] (test.cpp:33-35),
    // matching the PDF conditions in integral_approximation2.cpp:110-113.
    const Function uniform_pdf = [](double& x) {
        return x >= 0.0 && x <= 1.0 ? 1.0 : 0.0;
    };

    const double start = 0.5;  // In the PDF support, per test.cpp:33-35.
    // Injected draws below replace both engine distributions at source lines
    // integral_approximation2.cpp:90 and :92, so results do not depend on seed.
    const uint32_t seed = 12345;
    // Source lines 87 and 99-100 run count + discard transitions and emit only
    // the requested count after dropping the initial discard transitions.
    const uint32_t discard = 0;
    const uint32_t count = 1;
    const std::vector<double> minimal_expected = {0.75};

    DrawSequence minimal_normal({0.25});
    DrawSequence minimal_uniform({0.7});
    const auto minimal = generate_samples(
        start, uniform_pdf, count, discard, seed,
        [&]() { return minimal_normal.next(); },
        [&]() { return minimal_uniform.next(); });
    assert(minimal.size() == count);
    assert(std::abs(minimal[0] - minimal_expected[0]) < 1e-12);
    assert(minimal_normal.index == minimal_normal.values.size());
    assert(minimal_uniform.index == minimal_uniform.values.size());

    const uint32_t ordinary_discard = 2;
    const uint32_t ordinary_count = 5;
    // Seven prescribed proposals cover two discarded transitions and the five
    // returned samples. Every cumulative proposal remains in [0, 1].
    DrawSequence ordinary_normal({0.1, -0.15, 0.2, -0.25, 0.1, 0.05, -0.05});
    DrawSequence ordinary_uniform({0.2, 0.99, 0.5, 0.3, 0.8, 0.4, 0.6});
    const std::vector<double> ordinary_expected = {0.65, 0.4, 0.5, 0.55, 0.5};
    const auto ordinary = generate_samples(
        start, uniform_pdf, ordinary_count, ordinary_discard, seed,
        [&]() { return ordinary_normal.next(); },
        [&]() { return ordinary_uniform.next(); });
    assert(ordinary.size() == ordinary_count);
    for (std::size_t i = 0; i < ordinary_expected.size(); ++i) {
        assert(std::abs(ordinary[i] - ordinary_expected[i]) < 1e-12);
    }
    assert(ordinary_normal.index == ordinary_normal.values.size());
    assert(ordinary_uniform.index == ordinary_uniform.values.size());

    DrawSequence repeated_normal({0.25});
    DrawSequence repeated_uniform({0.7});
    const auto repeated = generate_samples(
        start, uniform_pdf, count, discard, seed,
        [&]() { return repeated_normal.next(); },
        [&]() { return repeated_uniform.next(); });
    assert(repeated == minimal);
}
