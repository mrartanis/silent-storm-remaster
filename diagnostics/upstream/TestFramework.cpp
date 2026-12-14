#include "TestFramework.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

#ifndef S2_TEST_FIXTURE_DIR
#define S2_TEST_FIXTURE_DIR ""
#endif

namespace UpstreamTests
{
namespace
{
struct TestEntry
{
    std::string name;
    TestBody body;
    TestSpec spec;
    bool hasCase;
    int caseNumber;
    std::string location;
};

struct ToolEntry
{
    int arity;
    ToolBody body;
    std::string location;
};

struct Registry
{
    SeedHandler seedHandler = nullptr;
    std::vector<TestEntry> tests;
    std::map<std::string, ToolEntry> tools;
    std::vector<std::string> errors;
};

Registry& GetRegistry()
{
    static Registry registry;
    return registry;
}

std::string Location(const char* file, int line)
{
    std::string path = file ? file : "";
    const size_t slash = path.find_last_of("/\\");
    const size_t diagnostics = path.rfind("diagnostics");
    if (diagnostics != std::string::npos)
        path = path.substr(diagnostics);
    else if (slash != std::string::npos)
        path = path.substr(slash + 1);
    std::replace(path.begin(), path.end(), '\\', '/');
    return path + ":" + std::to_string(line);
}

void Add(const std::string& name, TestBody body, const TestSpec& spec, bool hasCase, int caseNumber,
    const char* file, int line)
{
    GetRegistry().tests.push_back({name, body, spec, hasCase, caseNumber, Location(file, line)});
}

// Tests sorted by name; reports duplicate names.
std::vector<const TestEntry*> SortedTests(bool* duplicates)
{
    std::vector<const TestEntry*> tests;
    for (const TestEntry& test : GetRegistry().tests)
        tests.push_back(&test);
    std::sort(tests.begin(), tests.end(),
        [](const TestEntry* a, const TestEntry* b) { return a->name < b->name; });
    *duplicates = false;
    for (size_t i = 1; i < tests.size(); ++i)
        if (tests[i - 1]->name == tests[i]->name) {
            std::fprintf(stderr, "duplicate test %s: %s and %s\n", tests[i]->name.c_str(),
                tests[i - 1]->location.c_str(), tests[i]->location.c_str());
            *duplicates = true;
        }
    return tests;
}

std::string Requirements(const TestSpec& spec)
{
    std::string text;
    auto add = [&](const char* item) {
        if (!text.empty())
            text += ',';
        text += item;
    };
    if (spec.needs & TestSpec::DatabaseFlag)
        add("database");
    if (spec.needs & TestSpec::ResourcesFlag)
        add("resources");
    if (spec.needs & TestSpec::GameDirectoryFlag)
        add("game-directory");
    if (spec.environment & TestSpec::ProfileFlag)
        add("profile");
    if (spec.environment & TestSpec::HeadlessAudioFlag)
        add("headless-audio");
    if (spec.environment & TestSpec::DummyVideoFlag)
        add("dummy-video");
    if (spec.serial)
        add("serial");
    return text.empty() ? "-" : text;
}

void PrintUsage(std::FILE* stream)
{
    std::fprintf(stream,
        "Usage:\n"
        "  UpstreamBugTests --list [TEXT]          list tests whose name contains TEXT\n"
        "  UpstreamBugTests [--database PATH] [--resources PATH] [--fixtures DIR] [--seed N] TEST\n"
        "                                          run one test\n"
        "  UpstreamBugTests --tool COMMAND ARGS... run a helper command, e.g. a fixture writer\n"
        "  UpstreamBugTests --list-tools           list helper commands\n"
        "  UpstreamBugTests --ctest-manifest       machine-readable list for CMake discovery\n"
        "\n"
        "Run several tests through CTest or tools/run-tests.py: each test needs its own process.\n");
}

int List(const char* filter)
{
    bool duplicates = false;
    for (const TestEntry* test : SortedTests(&duplicates)) {
        if (filter && test->name.find(filter) == std::string::npos)
            continue;
        std::printf("%-56s %-40s %s\n", test->name.c_str(), Requirements(test->spec).c_str(),
            test->location.c_str());
    }
    return duplicates ? 1 : 0;
}

int Manifest()
{
    // name <TAB> requirements <TAB> labels <TAB> timeout
    bool duplicates = false;
    for (const TestEntry* test : SortedTests(&duplicates)) {
        std::string labels = test->spec.labels.empty() ? "-" : test->spec.labels;
        std::replace(labels.begin(), labels.end(), ';', ',');
        std::printf("%s\t%s\t%s\t%d\n", test->name.c_str(), Requirements(test->spec).c_str(), labels.c_str(),
            test->spec.timeout);
    }
    for (const std::string& error : GetRegistry().errors)
        std::fprintf(stderr, "%s\n", error.c_str());
    return duplicates || !GetRegistry().errors.empty() ? 1 : 0;
}

int RunTool(int argc, char** argv)
{
    const auto& tools = GetRegistry().tools;
    const auto tool = tools.find(argv[0]);
    if (tool == tools.end()) {
        std::fprintf(stderr, "FAIL: unknown tool %s\n", argv[0]);
        return 2;
    }
    if (argc - 1 != tool->second.arity) {
        std::fprintf(stderr, "FAIL: %s expects %d arguments\n", argv[0], tool->second.arity);
        return 2;
    }
    try {
        tool->second.body(argv + 1);
        std::printf("PASS: %s\n", argv[0]);
        return 0;
    } catch (const std::exception& error) {
        std::fprintf(stderr, "FAIL: %s: %s\n", argv[0], error.what());
        return 1;
    }
}
}

void Require(bool value, const char* message)
{
    if (!value)
        throw std::runtime_error(message);
}

TestSpec& TestSpec::Label(const char* label)
{
    if (!labels.empty())
        labels += ';';
    labels += label;
    return *this;
}

int TestContext::Case() const
{
    Require(hasCase, "Case() is available only in S2_TEST_CASES");
    return caseNumber;
}

const char* TestContext::Database() const
{
    Require(spec && (spec->needs & TestSpec::DatabaseFlag),
        "the test uses the game database but does not declare NeedsDatabase()");
    Require(!database.empty(), "this test needs --database <game.db>");
    return database.c_str();
}

const char* TestContext::Resources() const
{
    Require(spec && (spec->needs & TestSpec::ResourcesFlag),
        "the test uses game resources but does not declare NeedsResources()");
    Require(!resources.empty(), "this test needs --resources <res directory>");
    return resources.c_str();
}

const char* TestContext::Fixture(const char* file) const
{
    Require(!fixtures.empty(), "the fixture directory is unknown; pass --fixtures <dir>");
    fixture = fixtures + "/" + file;
    return fixture.c_str();
}

TestRegistration::TestRegistration(const char* name, TestBody body, const TestSpec& spec, const char* file,
    int line)
{
    Add(name, body, spec, false, 0, file, line);
}

TestRegistration::TestRegistration(const char* name, int first, int last, TestBody body, const TestSpec& spec,
    const char* file, int line)
{
    if (first > last)
        GetRegistry().errors.push_back(std::string("empty case range of ") + name + " at " + Location(file, line));
    for (int number = first; number <= last; ++number)
        Add(std::string(name) + std::to_string(number), body, spec, true, number, file, line);
}

ToolRegistration::ToolRegistration(const char* command, int arity, ToolBody body, const char* file, int line)
{
    auto& tools = GetRegistry().tools;
    if (tools.count(command))
        GetRegistry().errors.push_back(std::string("duplicate tool ") + command + " at " + Location(file, line));
    tools[command] = {arity, body, Location(file, line)};
}

void SetSeedHandler(SeedHandler handler)
{
    GetRegistry().seedHandler = handler;
}

int RunTestMain(int argc, char** argv)
{
    TestContext context;
    unsigned seed = kDefaultTestSeed;
    context.fixtures = S2_TEST_FIXTURE_DIR;
    const char* testName = nullptr;
    for (int i = 1; i < argc; ++i) {
        const std::string option = argv[i];
        auto value = [&]() -> const char* {
            if (i + 1 >= argc) {
                std::fprintf(stderr, "FAIL: %s needs a value\n", option.c_str());
                std::exit(2);
            }
            return argv[++i];
        };
        if (option == "--help" || option == "-h") {
            PrintUsage(stdout);
            return 0;
        } else if (option == "--list") {
            return List(i + 1 < argc ? argv[i + 1] : nullptr);
        } else if (option == "--list-tools") {
            for (const auto& tool : GetRegistry().tools)
                std::printf("%-40s %d arguments  %s\n", tool.first.c_str(), tool.second.arity,
                    tool.second.location.c_str());
            return 0;
        } else if (option == "--ctest-manifest") {
            return Manifest();
        } else if (option == "--tool") {
            if (i + 1 >= argc) {
                PrintUsage(stderr);
                return 2;
            }
            return RunTool(argc - i - 1, argv + i + 1);
        } else if (option == "--database") {
            context.database = value();
        } else if (option == "--resources") {
            context.resources = value();
        } else if (option == "--fixtures") {
            context.fixtures = value();
        } else if (option == "--seed") {
            seed = unsigned(std::strtoul(value(), nullptr, 0));
        } else if (!option.empty() && option[0] == '-') {
            std::fprintf(stderr, "FAIL: unknown option %s\n", option.c_str());
            PrintUsage(stderr);
            return 2;
        } else if (testName) {
            std::fprintf(stderr, "FAIL: run one test per process (%s and %s)\n", testName, argv[i]);
            return 2;
        } else {
            testName = argv[i];
        }
    }
    if (!testName) {
        PrintUsage(stderr);
        return 2;
    }
    const TestEntry* entry = nullptr;
    for (const TestEntry& test : GetRegistry().tests)
        if (test.name == testName)
            entry = &test;
    if (!entry) {
        std::fprintf(stderr, "FAIL: unknown test %s (see --list)\n", testName);
        return 2;
    }
    context.name = entry->name;
    context.spec = &entry->spec;
    context.hasCase = entry->hasCase;
    context.caseNumber = entry->caseNumber;
    try {
        if (GetRegistry().seedHandler)
            GetRegistry().seedHandler(seed);
        entry->body(context);
        std::printf("PASS: %s\n", entry->name.c_str());
        return 0;
    } catch (const std::exception& error) {
        std::fprintf(stderr, "FAIL: %s: %s\n", entry->name.c_str(), error.what());
        return 1;
    }
}
}
