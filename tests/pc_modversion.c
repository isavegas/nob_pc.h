#define NOB_IMPLEMENTATION
#define NOB_NO_ECHO
#include "../nob.h"
#define NOB_PC_IMPLEMENTATION
#include "../nob_pc.h"

int main(int argc, char** argv) {
    NOB_GO_REBUILD_URSELF(argc, argv);
    char* out = NULL;

    NOB_ASSERT(nob_pc_modversion("pkgconfig/raylib.pc", &out) && "Queries --modversion raylib.pc");
    NOB_ASSERT(strcmp(out, "6.0.0") == 0 && "Correct --modversion for raylib");

    // We're missing dependencies
/*
    NOB_ASSERT(nob_pc_modversion("pkgconfig/Qt6Core.pc", &out) && "Queries --modversion Qt6Core.pc");
    NOB_ASSERT(strcmp(out, "6.11.1") == 0 && "Correct --modversion for Qt6Core");
*/
    return 0;
}
