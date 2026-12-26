#define NOB_IMPLEMENTATION
#define NOB_NO_ECHO
#include "../nob.h"
#define NOB_PC_IMPLEMENTATION
#include "../nob_pc.h"

int main(int argc, char** argv) {
    NOB_GO_REBUILD_URSELF(argc, argv);

    NOB_ASSERT(nob_pc_exists("pkgconfig/raylib.pc") == 1 && "Queries --exists raylib.pc");

    // We're missing dependencies
    //NOB_ASSERT(nob_pc_exists("pkgconfig/Qt6Core.pc") == 1 && "Queries --exists Qt6Core.pc");

    NOB_ASSERT(nob_pc_exists("pkgconfig/known_missing.pc") == 0 && "Queries --exists known_missing.pc");

    return 0;
}
