#pragma once

// Regression test framework of UpstreamBugTests.
//
// A test is declared once, next to the code it exercises:
//
//     S2_TEST(UpstreamBurstRayPreviousHit) { BurstRayPrevious(0); }
//
//     S2_TEST(UpstreamAIContactCacheEnemy, Game().InGameDirectory().Timeout(60))
//     {
//         AIContactMembership(t.Database(), t.Resources(), 0, 0);
//     }
//
//     S2_TEST_CASES(NativeExplosiveModifierMath, 0, 17, Spec().Label("extended"))
//     {
//         ExplosiveModifierMath(t.Case());
//     }
//
// The name is the CTest name. S2_TEST_CASES registers Name0..Name17 and passes
// the number as t.Case(). Requirements and CTest properties are declared by the
// specification; CMake discovers the tests from the built executable, so there
// is no separate registration list. Tests that need the original game data are
// registered only when the build knows where it is.
//
// Every test runs in its own process and starts from a seeded game random
// generator (--seed N reproduces a run with another seed). Use Require() for checks.

#include <string>

namespace UpstreamTests
{
void Require(bool value, const char* message);

class TestSpec
{
public:
    // Original game.db and resource directory (passed as --database/--resources).
    TestSpec& NeedsDatabase() { needs |= DatabaseFlag; return *this; }
    TestSpec& NeedsResources() { needs |= ResourcesFlag; return *this; }
    TestSpec& NeedsGame() { return NeedsDatabase().NeedsResources(); }
    // Run with the original game directory as the working directory.
    TestSpec& InGameDirectory() { needs |= GameDirectoryFlag; return *this; }
    // S2_USER_DATA_DIR points to a profile directory owned by this test.
    TestSpec& UserProfile() { environment |= ProfileFlag; return *this; }
    // S2_AUDIO_HEADLESS=1.
    TestSpec& HeadlessAudio() { environment |= HeadlessAudioFlag; return *this; }
    // SDL_VIDEODRIVER=dummy.
    TestSpec& DummyVideo() { environment |= DummyVideoFlag; return *this; }
    // CTest label: extended, native-display, native-audio, native-input, native-save, native-world.
    TestSpec& Label(const char* label);
    TestSpec& Timeout(int seconds) { timeout = seconds; return *this; }
    // Never run concurrently with other tests.
    TestSpec& Serial() { serial = true; return *this; }

    enum : unsigned { DatabaseFlag = 1, ResourcesFlag = 2, GameDirectoryFlag = 4 };
    enum : unsigned { ProfileFlag = 1, HeadlessAudioFlag = 2, DummyVideoFlag = 4 };
    unsigned needs = 0;
    unsigned environment = 0;
    std::string labels;
    int timeout = 0;
    bool serial = false;
};

// Roots of a specification. They live in their own namespace so that test
// modules can keep functions with the same names.
namespace Specs
{
inline TestSpec Spec() { return TestSpec(); }
inline TestSpec Game() { return TestSpec().NeedsGame(); }
inline TestSpec Database() { return TestSpec().NeedsDatabase(); }
inline TestSpec Resources() { return TestSpec().NeedsResources(); }
}

class TestContext
{
public:
    const char* Name() const { return name.c_str(); }
    // Case number of an S2_TEST_CASES test.
    int Case() const;
    // Path of the original game.db; the test must declare NeedsDatabase().
    const char* Database() const;
    // Path of the original resource directory; the test must declare NeedsResources().
    const char* Resources() const;
    // Path of diagnostics/fixtures/<file>.
    const char* Fixture(const char* file) const;

    std::string name;
    const TestSpec* spec = nullptr;
    int caseNumber = 0;
    bool hasCase = false;
    std::string database;
    std::string resources;
    std::string fixtures;
    mutable std::string fixture;
};

using TestBody = void (*)(const TestContext&);
using ToolBody = void (*)(const char* const* arguments);

struct TestRegistration
{
    TestRegistration(const char* name, TestBody body, const TestSpec& spec, const char* file, int line);
    TestRegistration(const char* name, int first, int last, TestBody body, const TestSpec& spec,
        const char* file, int line);
};

struct ToolRegistration
{
    ToolRegistration(const char* command, int arity, ToolBody body, const char* file, int line);
};

inline TestSpec MakeSpec() { return TestSpec(); }
inline TestSpec MakeSpec(const TestSpec& spec) { return spec; }

// Called before every test with its seed (--seed, default kDefaultTestSeed) so
// that a test starts from the same game random state in every run.
using SeedHandler = void (*)(unsigned seed);
void SetSeedHandler(SeedHandler handler);
constexpr unsigned kDefaultTestSeed = 0x5eed;

int RunTestMain(int argc, char** argv);
}

#define S2_TEST_CONCAT_INNER(a, b) a##b
#define S2_TEST_CONCAT(a, b) S2_TEST_CONCAT_INNER(a, b)

// S2_TEST(Name[, specification]) { body using t }
#define S2_TEST(name, ...)                                                                          \
    static void S2TestBody_##name([[maybe_unused]] const ::UpstreamTests::TestContext& t);          \
    namespace S2TestRegistration_##name                                                             \
    {                                                                                               \
    using namespace ::UpstreamTests::Specs;                                                         \
    static const ::UpstreamTests::TestRegistration registration(                                    \
        #name, &S2TestBody_##name, ::UpstreamTests::MakeSpec(__VA_ARGS__), __FILE__, __LINE__);     \
    }                                                                                               \
    static void S2TestBody_##name([[maybe_unused]] const ::UpstreamTests::TestContext& t)

// S2_TEST_CASES(Name, first, last[, specification]) { body using t.Case() }
#define S2_TEST_CASES(name, first, last, ...)                                                       \
    static void S2TestBody_##name([[maybe_unused]] const ::UpstreamTests::TestContext& t);          \
    namespace S2TestRegistration_##name                                                             \
    {                                                                                               \
    using namespace ::UpstreamTests::Specs;                                                         \
    static const ::UpstreamTests::TestRegistration registration(#name, first, last,                 \
        &S2TestBody_##name, ::UpstreamTests::MakeSpec(__VA_ARGS__), __FILE__, __LINE__);            \
    }                                                                                               \
    static void S2TestBody_##name([[maybe_unused]] const ::UpstreamTests::TestContext& t)

// Helper command that is not a test, e.g. a fixture writer:
// S2_TOOL("command-name", argumentCount) { body using arguments[0..] }
#define S2_TOOL(command, arity)                                                                     \
    static void S2_TEST_CONCAT(S2ToolBody_, __LINE__)(const char* const* arguments);                \
    static const ::UpstreamTests::ToolRegistration S2_TEST_CONCAT(s2ToolRegistration_, __LINE__)(   \
        command, arity, &S2_TEST_CONCAT(S2ToolBody_, __LINE__), __FILE__, __LINE__);                \
    static void S2_TEST_CONCAT(S2ToolBody_, __LINE__)(const char* const* arguments)
