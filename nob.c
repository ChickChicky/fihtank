#define NOB_IMPLEMENTATION
#include "include/nob.h"

#define OUT_FOLDER "out/"

#define CFLAGS "-Wall", "-Wextra", "-O3", "-pedantic", "-Iinclude"

#define SRC_FOLDER "src/"
#define SRC_CFLAGS "-rdynamic"
#define SRC_LIBS "-ldl", "-lm"

#define LIB_FOLDER "lib/"
#define LIB_CFLAGS "-fpic", "-shared"
#define LIB_LIBS "-lm"

#define OUT_LIB_FOLDER OUT_FOLDER "lib/"

static const char *sources[] = {
    "main.c",
    "fihtank.c",
    "nob.c",
    NULL,
};

static Nob_Cmd cmd = {0};
static Nob_String_Builder sb = {0};

bool visit(Nob_Walk_Entry entry) {
    if (entry.level != 0)
        *entry.action = WALK_SKIP;

    if (entry.type != FILE_REGULAR || entry.level != 1)
        return true;

    size_t len = strlen(entry.path);
    if (len <= 2 || entry.path[len-1] != 'c' || entry.path[len-2] != '.')
        return true;

    sb.count = 0;
    nob_sb_append_cstr(&sb, OUT_LIB_FOLDER);
    nob_sb_append_cstr(&sb, nob_path_name(entry.path));
    sb.count -= 1;
    nob_sb_append_cstr(&sb, "so");
    nob_sb_append(&sb, '\0');
    nob_cmd_append(&cmd, "cc", CFLAGS, LIB_CFLAGS, "-o", strdup(sb.items), strdup(entry.path));
    if (!nob_cmd_run(&cmd)) {
        *entry.action = WALK_STOP;
        return false;
    }

    return true;
}

int main(int argc, char **argv) {
    NOB_GO_REBUILD_URSELF(argc, argv);

    if (!nob_mkdir_if_not_exists(OUT_FOLDER) || !nob_mkdir_if_not_exists(OUT_LIB_FOLDER))
        return 1;

    nob_cmd_append(&cmd, "cc", CFLAGS, SRC_CFLAGS, "-o", OUT_FOLDER"fihtank");
    for (const char **it = sources; *it != NULL; ++it) {
        sb.count = 0;
        nob_sb_append_cstr(&sb, SRC_FOLDER);
        nob_sb_append_cstr(&sb, *it);
        nob_sb_append(&sb, '\0');
        nob_cmd_append(&cmd, strdup(sb.items));
    }
    nob_cmd_append(&cmd, SRC_LIBS);
    if (!nob_cmd_run(&cmd)) 
        return 1;

    if (!nob_walk_dir(LIB_FOLDER, visit))
        return 1;

    return 0;
}
