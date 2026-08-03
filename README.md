
# nob_pc.h

Small addon for [nob.h](https://github.com/tsoding/nob.h) to add a bit of pkg-config support.

Note: `nob_pc.h` undefines `NOB_IMPLEMENTATION` to ensure its inclusion of `nob.h` doesn't cause linking errors. (Hint hint, maybe nob.h should take care of that.)

## Raylib speedrun
```c
#define NOB_IMPLEMENTATION
#include "nob.h"
#define NOB_PC_IMPLEMENTATION
#include "nob_pc.h"

int main(int argc, char **argv) {
    NOB_GO_REBUILD_URSELF(argc, argv);
    Nob_Cmd cmd = {0};
    nob_cc(&cmd);
    nob_cc_flags(&cmd);
    if (!nob_cmd_append_pc_cflags(&cmd, "raylib")) return 1;
    nob_cc_inputs(&cmd, "src/game.c");
    nob_cc_output(&cmd, "build/game");
    if (!nob_cmd_append_pc_libs(&cmd, "raylib")) return 1;
    if (!nob_cmd_run(&cmd)) return 1;
    nob_cmd_free(cmd);
}
```

## Tests

There are some basic tests in [tests/](./tests), although they definitely need to be fleshed out. I also *really* need to do some testing on Windows, as I highly doubt my shoddy Windows support will work.