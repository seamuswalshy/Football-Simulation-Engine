#pragma once
#include <cmath>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

namespace test {

struct TestCase {
    std::string name;
    std::function<void()> fn;
};

inline std::vector<TestCase>& registry() {
    static std::vector<TestCase> tests;
    return tests;
}

inline int registerTest(const char* name, std::function<void()> fn) {
    registry().push_back({name, std::move(fn)});
    return 0;
}

struct AssertionFailure : std::exception {
    std::string msg;
    explicit AssertionFailure(std::string m) : msg(std::move(m)) {}
    const char* what() const noexcept override { return msg.c_str(); }
};

inline int runAll() {
    int passed = 0, failed = 0;
    for (auto& tc : registry()) {
        try {
            tc.fn();
            std::cout << "  [PASS] " << tc.name << "\n";
            ++passed;
        } catch (const AssertionFailure& e) {
            std::cout << "  [FAIL] " << tc.name << "\n"
                      << "         " << e.what() << "\n";
            ++failed;
        } catch (const std::exception& e) {
            std::cout << "  [FAIL] " << tc.name << " (exception: " << e.what() << ")\n";
            ++failed;
        }
    }
    std::cout << "\n  Results: " << passed << " passed, "
              << failed << " failed, "
              << (passed + failed) << " total\n";
    return failed > 0 ? 1 : 0;
}

}  


#define TEST(name)                                                   \
    static void test_##name();                                       \
    static int reg_##name = test::registerTest(#name, test_##name);  \
    static void test_##name()

#define ASSERT_TRUE(expr)                                            \
    do { if (!(expr))                                                \
        throw test::AssertionFailure(                                \
            std::string(__FILE__) + ":" + std::to_string(__LINE__)   \
            + "  ASSERT_TRUE(" #expr ") failed");                    \
    } while(0)

#define ASSERT_FALSE(expr) ASSERT_TRUE(!(expr))

#define ASSERT_EQ(a, b)                                              \
    do { if ((a) != (b))                                             \
        throw test::AssertionFailure(                                \
            std::string(__FILE__) + ":" + std::to_string(__LINE__)   \
            + "  ASSERT_EQ(" #a ", " #b ") failed");                \
    } while(0)

#define ASSERT_NEAR(a, b, tol)                                       \
    do { if (std::fabs((a) - (b)) > (tol))                          \
        throw test::AssertionFailure(                                \
            std::string(__FILE__) + ":" + std::to_string(__LINE__)   \
            + "  ASSERT_NEAR(" #a ", " #b ", " #tol ") failed"      \
            + " (got " + std::to_string(a) + " vs "                 \
            + std::to_string(b) + ")");                              \
    } while(0)

#define ASSERT_GT(a, b)                                              \
    do { if (!((a) > (b)))                                           \
        throw test::AssertionFailure(                                \
            std::string(__FILE__) + ":" + std::to_string(__LINE__)   \
            + "  ASSERT_GT(" #a ", " #b ") failed"                  \
            + " (got " + std::to_string(a) + " vs "                 \
            + std::to_string(b) + ")");                              \
    } while(0)

#define ASSERT_LT(a, b)                                              \
    do { if (!((a) < (b)))                                           \
        throw test::AssertionFailure(                                \
            std::string(__FILE__) + ":" + std::to_string(__LINE__)   \
            + "  ASSERT_LT(" #a ", " #b ") failed"                  \
            + " (got " + std::to_string(a) + " vs "                 \
            + std::to_string(b) + ")");                              \
    } while(0)

#define ASSERT_GE(a, b)                                              \
    do { if (!((a) >= (b)))                                          \
        throw test::AssertionFailure(                                \
            std::string(__FILE__) + ":" + std::to_string(__LINE__)   \
            + "  ASSERT_GE(" #a ", " #b ") failed");                \
    } while(0)

#define ASSERT_LE(a, b)                                              \
    do { if (!((a) <= (b)))                                          \
        throw test::AssertionFailure(                                \
            std::string(__FILE__) + ":" + std::to_string(__LINE__)   \
            + "  ASSERT_LE(" #a ", " #b ") failed");                \
    } while(0)

#define RUN_ALL_TESTS() test::runAll()
