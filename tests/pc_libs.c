#define NOB_IMPLEMENTATION
#define NOB_NO_ECHO
#include "../nob.h"
#define NOB_PC_IMPLEMENTATION
#include "../nob_pc.h"

int main(int argc, char** argv) {
    NOB_GO_REBUILD_URSELF(argc, argv);
    char* out = NULL;

    NOB_ASSERT(nob_pc_libs("pkgconfig/raylib.pc", &out) && "Queries --libs raylib.pc");
    NOB_ASSERT(strcmp(out, "-L/usr/lib -lraylib") == 0 && "Correct --libs for raylib");

    NOB_ASSERT(nob_pc_libs_L("pkgconfig/raylib.pc", &out) && "Queries --libs-only-L raylib.pc");
    NOB_ASSERT(strcmp(out, "-L/usr/lib") == 0 && "Correct --libs-only-L flags for raylib");

    NOB_ASSERT(nob_pc_libs_l("pkgconfig/raylib.pc", &out) && "Queries --libs-only-l raylib.pc");
    NOB_ASSERT(strcmp(out, "-lraylib") == 0 && "Correct --libs-only-l for raylib");

    // We're missing dependencies
/*    NOB_ASSERT(nob_pc_libs("pkgconfig/Qt6Core.pc", &out) && "Queries --libs Qt6Core.pc");
    NOB_ASSERT(strcmp(out, "-lQt6Core") == 0 && "Correct -- for Qt6Core");

    NOB_ASSERT(nob_pc_libs_L("pkgconfig/Qt6Core.pc", &out) && "Queries --libs-only-L Qt6Core.pc");
    NOB_ASSERT(strcmp(out, "") == 0 && "Correct --libs-only-L for Qt6Core");

    NOB_ASSERT(nob_pc_libs_l("pkgconfig/Qt6Core.pc", &out) && "Queries --libs-only-l Qt6Core.pc");
    NOB_ASSERT(strcmp(out, "-lQt6Core") == 0 && "Correct --libs-only-l for Qt6Core");
*/
    return 0;
}
