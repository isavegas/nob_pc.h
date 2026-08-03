#define NOB_IMPLEMENTATION
#define NOB_NO_ECHO
#include "../nob.h"
#define NOB_PC_IMPLEMENTATION
#include "../nob_pc.h"

int main(int argc, char** argv) {
    NOB_GO_REBUILD_URSELF(argc, argv);
    char* out = NULL;

    NOB_ASSERT(nob_pc_found() && "Finds pkg-config");

    NOB_ASSERT(nob_pc_version(&out) && "Queries --version");
    NOB_ASSERT(strcmp(out, "") != 0 && "Version isn't empty, I guess (I don't want to vendor pkg-config)");

    return 0;
}