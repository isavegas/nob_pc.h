#define NOB_IMPLEMENTATION
#define NOB_NO_ECHO
#include "../nob.h"
#define NOB_PC_IMPLEMENTATION
#include "../nob_pc.h"

int main(int argc, char** argv) {
    NOB_GO_REBUILD_URSELF(argc, argv);
    char* out = NULL;

    NOB_ASSERT(nob_pc_cflags("pkgconfig/raylib.pc", &out) && "Queries --cflags raylib.pc");
    NOB_ASSERT(strcmp(out, "") == 0 && "Correct --cflags for raylib");

    NOB_ASSERT(nob_pc_cflags_I("pkgconfig/raylib.pc", &out) && "Queries --cflags-only-I raylib.pc");
    NOB_ASSERT(strcmp(out, "") == 0 && "Correct --cflags-only-I flags for raylib");

    NOB_ASSERT(nob_pc_cflags_other("pkgconfig/raylib.pc", &out) && "Queries --cflags-only-other raylib.pc");
    NOB_ASSERT(strcmp(out, "") == 0 && "Correct --cflags-only-other for raylib");

    NOB_ASSERT(nob_pc_cflags("pkgconfig/Qt6Core.pc", &out) && "Queries --cflags Qt6Core.pc");
    NOB_ASSERT(strcmp(out, "-I/usr/include/qt6/QtCore -I/usr/include/qt6 -DQT_CORE_LIB -I/usr/lib/qt6/mkspecs/linux-g++") == 0 && "Correct --cflags for Qt6Core");

    NOB_ASSERT(nob_pc_cflags_I("pkgconfig/Qt6Core.pc", &out) && "Queries --cflags-only-I Qt6Core.pc");
    NOB_ASSERT(strcmp(out, "-I/usr/include/qt6/QtCore -I/usr/include/qt6 -I/usr/lib/qt6/mkspecs/linux-g++") == 0 && "Correct --cflags-only-I flags for Qt6Core");

    NOB_ASSERT(nob_pc_cflags_other("pkgconfig/Qt6Core.pc", &out) && "Queries --cflags-only-other Qt6Core.pc");
    NOB_ASSERT(strcmp(out, "-DQT_CORE_LIB") == 0 && "Correct --cflags-only-other for Qt6Core");

    return 0;
}