/**
 * @file
 * @brief contains the definition of the function ::longest_common_string_length
 * @details
 * the function ::longest_common_string_length computes the length
 * of the longest common string which can be created of two input strings
 * by removing characters from them
 *
 * @author [Nikhil Arora](https://github.com/nikhilarora068)
 * @author [Piotr Idzik](https://github.com/vil02)
 */

#include <algorithm> /// for std::max and std::sort
#include <cassert>   /// for assert
#include <chrono>    /// for steady_clock
#include <iomanip>   /// for std::fixed and std::setprecision
#include <iostream>  /// for std::cout
#include <random>    /// for std::mt19937 and std::uniform_int_distribution
#include <string>    /// for std::string
#include <utility>   /// for std::move
#include <vector>    /// for std::vector

/**
 * @brief computes the length of the longest subsequence common to both inputs
 * @details For input lengths m = string_a.size() and n = string_b.size(), the
 * algorithm fills m*n dynamic programming states and allocates a table with
 * (m+1)*(n+1) entries. Its worst-case time and auxiliary-space complexities are
 * O((m+1)*(n+1)), commonly written O(m*n) when both inputs are non-empty.
 * @param string_a first input string
 * @param string_b second input string
 * @returns the length of the longest common subsequence
 */
std::size_t longest_common_string_length(const std::string& string_a,
                                         const std::string& string_b) {
    const auto size_a = string_a.size();
    const auto size_b = string_b.size();
    std::vector<std::vector<std::size_t>> sub_sols(
        size_a + 1, std::vector<std::size_t>(size_b + 1, 0));

    const auto limit = static_cast<std::size_t>(-1);
    for (std::size_t pos_a = size_a - 1; pos_a != limit; --pos_a) {
        for (std::size_t pos_b = size_b - 1; pos_b != limit; --pos_b) {
            if (string_a[pos_a] == string_b[pos_b]) {
                sub_sols[pos_a][pos_b] = 1 + sub_sols[pos_a + 1][pos_b + 1];
            } else {
                sub_sols[pos_a][pos_b] = std::max(sub_sols[pos_a + 1][pos_b],
                                                  sub_sols[pos_a][pos_b + 1]);
            }
        }
    }

    return sub_sols[0][0];
}

/**
 * @brief represents single example inputs and expected output of the function
 * ::longest_common_string_length
 */
struct TestCase {
    const std::string string_a;
    const std::string string_b;
    const std::size_t common_string_len;

    TestCase(std::string string_a, std::string string_b,
             const std::size_t in_common_string_len)
        : string_a(std::move(string_a)),
          string_b(std::move(string_b)),
          common_string_len(in_common_string_len) {}
};

/**
 * @return example data used in the tests of ::longest_common_string_length
 */
std::vector<TestCase> get_test_cases() {
    return {TestCase("", "", 0),
            TestCase("ab", "ab", 2),
            TestCase("ab", "ba", 1),
            TestCase("", "xyz", 0),
            TestCase("abcde", "ace", 3),
            TestCase("BADANA", "ANADA", 3),
            TestCase("BADANA", "CANADAS", 3),
            TestCase("a1a234a5aaaa6", "A1AAAA234AAA56AAAAA", 6),
            TestCase("123x", "123", 3),
            TestCase("12x3x", "123", 3),
            TestCase("1x2x3x", "123", 3),
            TestCase("x1x2x3x", "123", 3),
            // The shared subsequence "ab" has length 2. No length-3
            // subsequence can be shared by these distinct length-3 inputs.
            TestCase("aab", "aba", 2),
            TestCase("x12x3x", "123", 3)};
}

/**
 * @brief checks the function ::longest_common_string_length agains example data
 * @param test_cases list of test cases
 * @tparam type representing a list of test cases
 */
template <typename TestCases>
static void test_longest_common_string_length(const TestCases& test_cases) {
    for (const auto& cur_tc : test_cases) {
        assert(longest_common_string_length(cur_tc.string_a, cur_tc.string_b) ==
               cur_tc.common_string_len);
    }
}

/**
 * @brief checks if the function ::longest_common_string_length returns the same
 * result when its argument are flipped
 * @param test_cases list of test cases
 * @tparam type representing a list of test cases
 */
template <typename TestCases>
static void test_longest_common_string_length_is_symmetric(
    const TestCases& test_cases) {
    for (const auto& cur_tc : test_cases) {
        assert(longest_common_string_length(cur_tc.string_b, cur_tc.string_a) ==
               cur_tc.common_string_len);
    }
}

/**
 * @brief reverses a given string
 * @param in_str input string
 * @return the string in which the characters appear in the reversed order as in
 * in_str
 */
std::string reverse_str(const std::string& in_str) {
    return {in_str.rbegin(), in_str.rend()};
}

/**
 * @brief checks if the function ::longest_common_string_length returns the same
 * result when its inputs are reversed
 * @param test_cases list of test cases
 * @tparam type representing a list of test cases
 */
template <typename TestCases>
static void test_longest_common_string_length_for_reversed_inputs(
    const TestCases& test_cases) {
    for (const auto& cur_tc : test_cases) {
        assert(longest_common_string_length(reverse_str(cur_tc.string_a),
                                            reverse_str(cur_tc.string_b)) ==
               cur_tc.common_string_len);
    }
}

/**
 * @brief runs all tests for ::longest_common_string_length funcion
 */
static void tests() {
    const auto test_cases = get_test_cases();
    assert(test_cases.size() > 0);
    test_longest_common_string_length(test_cases);
    test_longest_common_string_length_is_symmetric(test_cases);
    test_longest_common_string_length_for_reversed_inputs(test_cases);

    std::cout << "All tests have successfully passed!\n";
}

/**
 * @brief creates a fixed-seed input over four symbols starting at first_char
 * @param length number of characters to create
 * @param first_char first character in this input's alphabet
 * @param generator deterministic random generator
 * @returns a newly generated string
 */
static std::string make_scaling_input(const std::size_t length,
                                      const char first_char,
                                      std::mt19937& generator) {
    std::uniform_int_distribution<int> symbol(0, 3);
    std::string result(length, ' ');
    for (auto& character : result) {
        character = static_cast<char>(first_char + symbol(generator));
    }
    return result;
}

/**
 * @brief measures the DP work for three square input sizes
 * @details Each pair is freshly generated outside the timed interval using a
 * fixed seed. The disjoint alphabets make the expected result 0 independently
 * known; correctness assertions run after each measurement. Only the function
 * call is timed, excluding process startup, input generation, I/O and build.
 */
static void measure_scaling() {
    constexpr std::size_t repetitions = 5;
    constexpr std::size_t sizes[] = {256, 512, 1024};
    std::mt19937 generator(20261212U);

    for (const auto length : sizes) {
        std::vector<double> elapsed_microseconds;
        elapsed_microseconds.reserve(repetitions);
        for (std::size_t repetition = 0; repetition < repetitions;
             ++repetition) {
            const auto string_a = make_scaling_input(length, 'a', generator);
            const auto string_b = make_scaling_input(length, 'w', generator);

            const auto start = std::chrono::steady_clock::now();
            const auto actual =
                longest_common_string_length(string_a, string_b);
            const auto finish = std::chrono::steady_clock::now();

            elapsed_microseconds.push_back(
                std::chrono::duration<double, std::micro>(finish - start)
                    .count());
            assert(actual == 0);
        }

        std::sort(elapsed_microseconds.begin(), elapsed_microseconds.end());
        const auto minimum = elapsed_microseconds.front();
        const auto median = elapsed_microseconds[repetitions / 2];
        const auto maximum = elapsed_microseconds.back();
        std::cout << std::fixed << std::setprecision(2)
                  << "Scaling n=" << length << ", repetitions=" << repetitions
                  << ", result=0, median_us=" << median << ", range_us="
                  << minimum << ".." << maximum << '\n';
    }
}

/**
 * @brief Main function
 * @returns 0 on exit
 */
int main() {
    tests();
    measure_scaling();
    return 0;
}
