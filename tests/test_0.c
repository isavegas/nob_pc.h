#define NOB_IMPLEMENTATION
#define NOB_NO_ECHO
#include "../nob.h"

int main(int argc, char** argv) {
    NOB_GO_REBUILD_URSELF(argc, argv);
    NOB_ASSERT(1 == 1 && "Dummy test");
    return 0;
}