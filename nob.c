#define NOB_IMPLEMENTATION
#define NOB_NO_ECHO
#include "nob.h"


// Scrappy little test runner

#define BUILD_DIR "build/"
#define TESTS_DIR "tests"

const size_t build_dir_len = strlen(BUILD_DIR);

bool run_test(const char* path) {
    bool result = true;
    Nob_Cmd cmd = {0};
    char* name = calloc(strlen(path) + build_dir_len, sizeof(char));
    if (name == NULL) {nob_log(NOB_ERROR, "calloc failed"); nob_return_defer(false);}
    memcpy(name, BUILD_DIR, build_dir_len);
    memcpy(name + build_dir_len, path, strlen(path) - 2);

    nob_cc(&cmd);
    nob_cc_output(&cmd, name);
    nob_cc_inputs(&cmd, path);
    nob_cc_flags(&cmd);

    if (!nob_cmd_run(&cmd)) {return false;}

    nob_log(NOB_INFO, "Running %s", name);
    nob_cmd_append(&cmd, name);
    if (!nob_cmd_run(&cmd)) {nob_log(NOB_INFO, "%s failed", name); nob_return_defer(false);}
    nob_log(NOB_INFO, "%s succeeded", name);

defer:
    if (name != NULL)
        free(name);
    nob_cmd_free(cmd);
    return result;
}

typedef struct test_status {
    size_t count;
    size_t success;
} test_status_t;

bool handle_entry(Nob_Walk_Entry entry) {
    if (entry.type == FILE_REGULAR && strcmp(&entry.path[strlen(entry.path)-2], ".c") == 0) {
      test_status_t *status = (test_status_t*)entry.data;
      if (entry.type == FILE_REGULAR) status->count += 1;
      bool result = run_test(entry.path);
      if (result)
        status->success += 1;
    }
    return true;
}

int main(int argc, char** argv) {
    NOB_GO_REBUILD_URSELF(argc, argv);
    // Only look at the bundled .pc files, never the system ones
    setenv("PKG_CONFIG_LIBDIR", "pkgconfig", 1);
    unsetenv("PKG_CONFIG_PATH");
    // Don't filter system directories, which differ from machine to machine
    setenv("PKG_CONFIG_ALLOW_SYSTEM_CFLAGS", "1", 1);
    setenv("PKG_CONFIG_ALLOW_SYSTEM_LIBS", "1", 1);

    test_status_t status = {0};
    const char *dir_path = TESTS_DIR;
    nob_mkdir_if_not_exists(BUILD_DIR);
    nob_mkdir_if_not_exists(BUILD_DIR"/"TESTS_DIR);
    if (!nob_walk_dir(TESTS_DIR, handle_entry, .data = &status)) return 1;
    nob_log(NOB_INFO, "Test Results: %zu/%zu", status.success, status.count);

    return 0;
}
