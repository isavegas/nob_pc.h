#define NOB_IMPLEMENTATION
#define NOB_NO_ECHO
#include "../nob.h"

int main(int argc, char** argv) {
    NOB_GO_REBUILD_URSELF(argc, argv);

    nob_log(NOB_INFO, "> Should pass");
    NOB_ASSERT(1 == 1 && "Failure!");
    return 0;
}