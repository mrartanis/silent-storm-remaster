#include "upstream/TestFramework.h"

// Tests are declared with S2_TEST in diagnostics/upstream/*.cpp; see TestFramework.h.
int main(int argc, char** argv)
{
    return UpstreamTests::RunTestMain(argc, argv);
}
