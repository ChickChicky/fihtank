#include "fihtank.h"

#include <dlfcn.h>
#include <string.h>
#include <stdlib.h>

// TODO: Add depth

static char temp[16] = {0};

void ft_style_render_delta( ft_style old, ft_style new, Nob_String_Builder *sb ) {
    if (new.fg.t != old.fg.t || (old.fg.t != FT_COLOR_NONE && (old.fg.t == FT_COLOR_8BIT ? new.fg.n != old.fg.n : (new.fg.r != old.fg.r || new.fg.g != old.fg.g || new.fg.b != old.fg.b)))) {
        if (new.fg.t == FT_COLOR_NONE)
            nob_sb_append_cstr(sb, "\x1b[39m");
        else if (new.fg.t == FT_COLOR_8BIT) {
            if (new.fg.n <= 15)
                nob_sb_appendf(sb, "\x1b[%dm", (new.fg.n<=7 ? 30 : 82)+new.fg.n);
            else
                nob_sb_appendf(sb, "\x1b[38;5;%dm", new.fg.n);
        }
        else if (new.fg.t == FT_COLOR_24BIT)
            nob_sb_appendf(sb, "\x1b[38;2;%d;%d;%dm", new.fg.r, new.fg.g, new.fg.b);
    }

    if (new.bg.t != old.bg.t || (old.bg.t != FT_COLOR_NONE && (old.bg.t == FT_COLOR_8BIT ? new.bg.n != old.bg.n : (new.bg.r != old.bg.r || new.bg.g != old.bg.g || new.bg.b != old.bg.b)))) {
        if (new.bg.t == FT_COLOR_NONE)
            nob_sb_append_cstr(sb, "\x1b[49m");
        else if (new.bg.t == FT_COLOR_8BIT) {
            if (new.bg.n <= 15)
                nob_sb_appendf(sb, "\x1b[%dm", (new.bg.n<=7 ? 40 : 92)+new.bg.n);
            else
                nob_sb_appendf(sb, "\x1b[48;5;%dm", new.bg.n);
        }
        else if (new.bg.t == FT_COLOR_24BIT)
            nob_sb_appendf(sb, "\x1b[48;2;%d;%d;%dm", new.bg.r, new.bg.g, new.bg.b);
    }

    uint8_t flagdelta = old.flags ^ new.flags;

    if ((flagdelta & FT_STYLE_BOLD) != 0)      nob_sb_append_cstr(sb, (new.flags & FT_STYLE_BOLD) != 0      ? "\x1b[1m" : "\x1b[22m");
    if ((flagdelta & FT_STYLE_ITALIC) != 0)    nob_sb_append_cstr(sb, (new.flags & FT_STYLE_ITALIC) != 0    ? "\x1b[3m" : "\x1b[23m");
    if ((flagdelta & FT_STYLE_UNDERLINE) != 0) nob_sb_append_cstr(sb, (new.flags & FT_STYLE_UNDERLINE) != 0 ? "\x1b[4m" : "\x1b[24m");
    if ((flagdelta & FT_STYLE_REVERT) != 0)    nob_sb_append_cstr(sb, (new.flags & FT_STYLE_REVERT) != 0    ? "\x1b[7m" : "\x1b[27m");
    if ((flagdelta & FT_STYLE_STRIKE) != 0)    nob_sb_append_cstr(sb, (new.flags & FT_STYLE_STRIKE) != 0    ? "\x1b[9m" : "\x1b[29m");
}

void ft_style_apply_prop( ft_style *style, const char *name, const char *value ) {
    size_t len = value != NULL ? strlen(value) : 0;

    if (strcmp(name, "fg") == 0 || strcmp(name, "bg") == 0) {
        ft_color *color = strcmp(name, "fg") == 0 ? &style->fg : &style->bg;
        if (len == 0 || strcmp(value, "none") == 0 || strcmp(value, "-") == 0)
            { color->t = FT_COLOR_NONE; }
        else if (strcmp(value, "-black") == 0 || strcmp(value, "b") == 0 || strcmp(value, "0") == 0)
            { color->t = FT_COLOR_8BIT; color->n = 0; }
        else if (strcmp(value, "-red") == 0 || strcmp(value, "r") == 0 || strcmp(value, "1") == 0)
            { color->t = FT_COLOR_8BIT; color->n = 1; }
        else if (strcmp(value, "-green") == 0 || strcmp(value, "g") == 0 || strcmp(value, "2") == 0)
            { color->t = FT_COLOR_8BIT; color->n = 2; }
        else if (strcmp(value, "-yellow") == 0 || strcmp(value, "y") == 0 || strcmp(value, "3") == 0)
            { color->t = FT_COLOR_8BIT; color->n = 3; }
        else if (strcmp(value, "-blue") == 0 || strcmp(value, "b") == 0 || strcmp(value, "4") == 0)
            { color->t = FT_COLOR_8BIT; color->n = 4; }
        else if (strcmp(value, "-magenta") == 0 || strcmp(value, "m") == 0 || strcmp(value, "5") == 0)
            { color->t = FT_COLOR_8BIT; color->n = 5; }
        else if (strcmp(value, "-cyan") == 0 || strcmp(value, "c") == 0 || strcmp(value, "6") == 0)
            { color->t = FT_COLOR_8BIT; color->n = 6; }
        else if (strcmp(value, "-white") == 0 || strcmp(value, "w") == 0 || strcmp(value, "7") == 0)
            { color->t = FT_COLOR_8BIT; color->n = 7; }
        else if (strcmp(value, "+black") == 0 || strcmp(value, "+b") == 0 || strcmp(value, "black") == 0 || strcmp(value, "b") == 0 || strcmp(value, "8") == 0)
            { color->t = FT_COLOR_8BIT; color->n = 8; }
        else if (strcmp(value, "+red") == 0 || strcmp(value, "+r") == 0 || strcmp(value, "red") == 0 || strcmp(value, "r") == 0 || strcmp(value, "9") == 0)
            { color->t = FT_COLOR_8BIT; color->n = 9; }
        else if (strcmp(value, "+green") == 0 || strcmp(value, "+g") == 0 || strcmp(value, "green") == 0 || strcmp(value, "g") == 0 || strcmp(value, "10") == 0)
            { color->t = FT_COLOR_8BIT; color->n = 10; }
        else if (strcmp(value, "+yellow") == 0 || strcmp(value, "+y") == 0 || strcmp(value, "yellow") == 0 || strcmp(value, "y") == 0 || strcmp(value, "11") == 0)
            { color->t = FT_COLOR_8BIT; color->n = 11; }
        else if (strcmp(value, "+blue") == 0 || strcmp(value, "+b") == 0 || strcmp(value, "blue") == 0 || strcmp(value, "b") == 0 || strcmp(value, "12") == 0)
            { color->t = FT_COLOR_8BIT; color->n = 12; }
        else if (strcmp(value, "+magenta") == 0 || strcmp(value, "+m") == 0 || strcmp(value, "magenta") == 0 || strcmp(value, "m") == 0 || strcmp(value, "13") == 0)
            { color->t = FT_COLOR_8BIT; color->n = 13; }
        else if (strcmp(value, "+cyan") == 0 || strcmp(value, "+c") == 0 || strcmp(value, "cyan") == 0 || strcmp(value, "c") == 0 || strcmp(value, "14") == 0)
            { color->t = FT_COLOR_8BIT; color->n = 14; }
        else if (strcmp(value, "+white") == 0 || strcmp(value, "+w") == 0 || strcmp(value, "white") == 0 || strcmp(value, "w") == 0 || strcmp(value, "15") == 0)
            { color->t = FT_COLOR_8BIT; color->n = 15; }
        else if (len < 4)
            { color->t = FT_COLOR_8BIT; color->n = strtol(value, NULL, 10); }
        else if (len == 6)
            { color->t = FT_COLOR_24BIT;
              temp[2] = '\0',
              temp[0] = value[0];
              temp[1] = value[1];
              color->r = strtol(temp, NULL, 16);
              temp[0] = value[2];
              temp[1] = value[3];
              color->g = strtol(temp, NULL, 16);
              temp[0] = value[4];
              temp[1] = value[5];
              color->b = strtol(temp, NULL, 16); }
    }
}

ft_canvas ft_canvas_sub( ft_canvas *src, size_t ox, size_t oy, size_t height, size_t width ) {
    return (ft_canvas){
        .cells = src->cells + ox + oy*src->stride,
        .stride = src->stride,
        .width = width ? width : (src->width - ox),
        .height = height ? height : (src->height - oy)
    };
}

void ft_canvas_clone( ft_canvas *dest, ft_canvas *src ) {
    dest->cells = malloc(sizeof(*dest->cells) * src->width * src->height);
    ft_canvas_blit(dest, src, 0, 0);
}

void ft_canvas_blit( ft_canvas *dest, ft_canvas *src, ssize_t ox, ssize_t oy ) {
    if (src->cells == NULL || dest->cells == NULL)
        return;
    // for (size_t y = oy < 0 ? 0 : (size_t)oy; y < dest->height && (ssize_t)y < ((ssize_t)src->height+oy); ++y) {
    //     for (size_t x = ox < 0 ? 0 : (size_t)ox; x < dest->width && (ssize_t)x < (ox+(ssize_t)src->width); ++x) {
    //         dest->cells[x+y*dest->stride] = src->cells[x-ox+(y-ox)*src->stride];
    //     }
    // }
    // TODO: optimize inner loop w/ memcpy
    for (size_t y = oy < 0 ? (size_t)-oy : 0; y < src->height && (ssize_t)y+oy < (ssize_t)dest->height; ++y) {
        for (size_t x = ox < 0 ? (size_t)-ox : 0; x < src->width && (ssize_t)x+ox < (ssize_t)dest->width; ++x) {
            dest->cells[(size_t)((ssize_t)x+ox)+(size_t)((ssize_t)y+oy)*dest->stride] = src->cells[x+y*src->stride];
        }
    }
}

void ft_canvas_from_template( ft_canvas *dest, const char *template ) {
    int bracket_state = 0;

    size_t width = 0;
    size_t height = 0;
    {
        size_t curwidth = 0;
        for (const char *c = template; *c != '\0'; ++c) {
            if (bracket_state != 0) {
                if (bracket_state == 1) {
                    if (*c == '{') {
                        bracket_state = 0;
                        if (curwidth++ == 0)
                            height++;
                        if (curwidth > width)
                            width = curwidth;
                        continue;
                    }
                    bracket_state = 2;
                }
                else if (bracket_state == 2) {
                    if (*c == '}')
                        bracket_state = 0;
                }
            }
            else if (*c == '\n')
                curwidth = 0;
            else if (*c == '{')
                bracket_state = 1;
            else {
                if (curwidth++ == 0)
                    height++;
                if (curwidth > width)
                    width = curwidth;
            }
        }
    }

    if (bracket_state != 0)
        // TODO: This is bad!
        return;
    
    dest->cells = malloc(width*height*sizeof(*dest->cells));
    dest->width = width;
    dest->stride = width;
    dest->height = height;

    Nob_String_Builder bracket_name = {0};
    Nob_String_Builder bracket_value = {0};

    ft_style style = {0};
    
    size_t y = 0;
    size_t x = 0;
    for (const char *c = template; *c != '\0'; ++c) {
        if (bracket_state != 0) {
            if (bracket_state == 1) {
                if (*c == '{') {
                    bracket_state = 0;
                    dest->cells[x+y*dest->stride].c = '{';
                    dest->cells[x+y*dest->stride].s = style;
                    x++;
                    continue;
                }
                else {
                    bracket_state = 2;
                    bracket_name.count = 0;
                    bracket_value.count = 0;
                }
            }
            if (bracket_state == 2) {
                if (*c == ':')
                    bracket_state = 3;
                else if (*c == ',' || *c == '}') {
                    nob_sb_append(&bracket_name, '\0');
                    nob_sb_append(&bracket_value, '\0');
                    ft_style_apply_prop(&style, bracket_name.items, bracket_value.items);
                    if (*c == '}') {
                        bracket_state = 0;
                        continue;
                    }
                    bracket_state = 2;
                    bracket_name.count = 0;
                    bracket_value.count = 0;
                }
                else
                    nob_sb_append(&bracket_name, *c);
            }
            else if (bracket_state == 3) {
                if (*c == ',' || *c == '}') {
                    nob_sb_append(&bracket_name, '\0');
                    nob_sb_append(&bracket_value, '\0');
                    ft_style_apply_prop(&style, bracket_name.items, bracket_value.items);
                    if (*c == '}') {
                        bracket_state = 0;
                        continue;
                    }
                    bracket_state = 2;
                    bracket_name.count = 0;
                    bracket_value.count = 0;
                }
                else
                    nob_sb_append(&bracket_value, *c);
            }
        }
        else if (*c == '\n')
            y++, x = 0;
        else if (*c == '{')
            bracket_state = 1;
        else {
            dest->cells[x+y*dest->stride].c = *c;
            dest->cells[x+y*dest->stride].s = style;
            x++;
        }
    }

    if (bracket_name.items != NULL)
        nob_sb_free(bracket_name);
    if (bracket_value.items != NULL)
        nob_sb_free(bracket_value);
}

void ft_canvas_render( ft_canvas *canvas, Nob_String_Builder *sb ) {
    ft_style style = {0};

    for (size_t y = 0; y < canvas->height; ++y) {
        for (size_t x = 0; x < canvas->width; ++x) {
            ft_cell *cell = &canvas->cells[x+y*canvas->stride];
            ft_style_render_delta(style, cell->s, sb);
            style = cell->s;
            // TODO: ensure character can actually be displayed
            nob_sb_append(sb, cell->c ? cell->c : ' ');
        }
        if (y+1 != canvas->height)
            nob_sb_append(sb, '\n');
    }

    ft_style_render_delta(style, (ft_style){0}, sb);
}

void ft_canvas_set( ft_canvas *canvas, ssize_t rx, ssize_t ry, char c, ft_style style ) {
    if (rx < 0 || ry < 0)
        return;
    size_t x = (size_t)rx;
    size_t y = (size_t)ry;
    if (x >= canvas->width || y >= canvas->height)
        return;
    ft_cell *cell = canvas->cells+x+y*canvas->stride;
    cell->c = c;
    cell->s = style;
}

void ft_fihtank_add_objdef( ft_fihtank *tank, const ft_objdef *def ) {
    nob_da_append(&tank->lib, def);
}

void ft_fihtank_loadlib_file( ft_fihtank *tank, const char *path ) {
    const char *error;

    void *handle = dlopen(path, RTLD_NOW);
    if (!handle) {
        ft_panic("Failed to load library file '%s':\n%s", path, dlerror());
        return;
    }
    dlerror();

    ft_fih_init_proto obj_init;
    
    *(void**)&obj_init = dlsym(handle, "obj_init");
    if ((error = dlerror()) != NULL) {
        ft_panic("Failed to init library file '%s':\n%s", path, error);
        return;
    }
    
    obj_init(tank);
}

void ft_fihtank_loadlib_folder( ft_fihtank *tank, const char *path ) {
    DIR *dir;
    if ((dir = opendir(path)) == NULL) {
        ft_panic("Failed to open library folder '%s':\n%s", path, strerror(errno));
        return;
    }
    
    Nob_String_Builder sb = {0};
    size_t pathlen = strlen(path);
    if (path[pathlen-1] == '/')
        pathlen--;
    nob_sb_append_buf(&sb, path, pathlen);
    nob_sb_append(&sb, '/');
    
    struct dirent *ent;
    while ((ent = readdir(dir)) != NULL) {
        if (ent->d_name[0] == '.' || ent->d_name[0] == 0)
            continue;
        if ((ent->d_type & DT_REG) != 0) {
            sb.count = pathlen + 1;
            nob_sb_append_cstr(&sb, ent->d_name);
            nob_sb_append(&sb, '\0');
            ft_fihtank_loadlib_file(tank, sb.items);
        }
        // TODO: recurse into sub-directories?
    }

    nob_sb_free(sb);
}

void ft_fihtank_objadd( ft_fihtank *tank, const ft_objdef *def, void *param ) {
    if (tank == NULL || def == NULL)
        return;
    void *obj = def->init(tank, param);
    if (obj == NULL)
        return;
    for (size_t i = 0; i < tank->objects.count; ++i) {
        if (tank->objects.items[i].obj == obj)
            return;
    }
    nob_da_append(&tank->objects, ((ft_obj){
        .def = def,
        .obj = obj,
        .flags = 0
    }));
}

const ft_objdef *ft_fihtank_objdef_lookup( ft_fihtank *tank, const char *name, ft_obj_type type ) {
    if (tank == NULL || name == NULL)
        return NULL;
    for (size_t i = 0; i < tank->lib.count; ++i) {
        if (tank->lib.items[i]->type == type && strcmp(tank->lib.items[i]->name, name) == 0)
            return tank->lib.items[i];
    }
    return NULL;
}

void ft_fihtank_objadd_fromlib( ft_fihtank *tank, const char *name, ft_obj_type type, void *param ) {
    ft_fihtank_objadd(tank, ft_fihtank_objdef_lookup(tank, name, type), param);
}

void ft_fihtank_objdel( ft_fihtank *tank, void *obj ) {
    ft_obj *it;
    for (size_t i = 0; i < tank->objects.count; ++i) {
        it = tank->objects.items+i;
        if (it->obj == obj) {
            it->flags |= FT_OBJ_FLAGS_DELETE;
            it->def->destroy(obj, tank);
            it->obj = NULL;
            it->def = NULL;
            return;
        }
    }
}

void ft_panic( const char *fmt, ... ) {
    printf("\x1b[?1049l\x1b[91mOh no!\x1b[39m Fihtank has panicked!\n\n");
    va_list args;
    va_start(args, fmt);
    vprintf(fmt, args);
    printf("\n\n");
    exit(1);
}
