#ifndef FIHTANK_H
#define FIHTANK_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>
#include <stdnoreturn.h>

#include "nob.h"

#define FT_STYLE_BOLD      0x01
#define FT_STYLE_ITALIC    0x02
#define FT_STYLE_UNDERLINE 0x04
#define FT_STYLE_REVERT    0x08
#define FT_STYLE_STRIKE    0x10

#define FT_OBJ_FLAGS_DELETE 0x01

#ifndef FT_FUNC_ATTR
    #define FT_FUNC_ATTR
#endif // FT_FUNC_ATTR

typedef struct ft_color ft_color;
typedef struct ft_style ft_style;
typedef struct ft_cell ft_cell;
typedef struct ft_canvas ft_canvas;

typedef struct ft_objdef ft_objdef;
typedef struct ft_fihdef ft_fihdef;

typedef struct ft_obj ft_obj;
typedef struct ft_objects ft_objects;
typedef struct ft_objlib ft_objlib;
typedef struct ft_fihtank ft_fihtank;

typedef enum ft_color_type {
    FT_COLOR_NONE,
    FT_COLOR_8BIT,
    FT_COLOR_24BIT,
} ft_color_type;

typedef enum ft_obj_type {
    FT_OBJ_FIH,
    FT_OBJ_DECOR,
    FT_OBJ_PARTICLE,
    FT_OBJ_BOAT,
} ft_obj_type;

struct ft_color {
    ft_color_type t;
    union {
        uint8_t n;
        uint8_t r;
    };
    uint8_t g;
    uint8_t b;
};

struct ft_style {
    uint8_t flags;
    ft_color fg;
    ft_color bg;
};

struct ft_cell {
    char c;
    ft_style s;
};

struct ft_canvas {
    ft_cell *cells;
    size_t width;
    size_t stride;
    size_t height;
};

struct ft_objdef {
    const char *name;
    ft_obj_type type;
    void *(*init)(ft_fihtank *tank, void *param);
    void (*render)(void *instance, ft_fihtank *tank, ft_canvas*);
    void (*tick)(void *instance, ft_fihtank *tank);
    void (*destroy)(void *instance, ft_fihtank *tank);
};

struct ft_fihdef {
    ft_objdef objdef;
    
    float spawn_weight;
};

struct ft_obj {
    const ft_objdef *def;
    void *obj;
    uint32_t flags;
};

struct ft_objects {
    ft_obj *items;
    size_t count;
    size_t capacity;
};

struct ft_objlib {
    const ft_objdef **items;
    size_t count;
    size_t capacity;
};

struct ft_fihtank {
    ft_objects objects;
    ft_objlib lib;
    size_t width;
    size_t height;
    size_t skysize;
    // TODO: add mallocs list
};

/** Renders a string that makes the current style from one to another */
FT_FUNC_ATTR void ft_style_render_delta( ft_style old, ft_style new, Nob_String_Builder *sb );
/** Applies a property to a style
 * 
 * Available properties:
 * * fg: [color] Changes the foreground color (provide empty value to reset)
 * * bg: [color] Changes the background color (provide empty value to reset)
 * 
 * color:
 * * none: resets the value
 * * named: black / red / green / yellow / blue / magenta / cyan / white (prefix with +/- for light/dark version, + is default, e.g. -red) (can be shortened with only the first letter, e.g. w)
 * * 8-bit: decimal value 0-255 (e.g. 212 for pink)
 * * 24-bit: RRGGBB hex string (e.g. FF87D7 for same color)
 * 
*/
FT_FUNC_ATTR void ft_style_apply_prop( ft_style *style, const char *name, const char *value );

/** Creates a sub-canvas that still references the original cells, but offset by ox,oy, and with the given size (0 to fill) */
FT_FUNC_ATTR ft_canvas ft_canvas_sub( ft_canvas *src, size_t ox, size_t oy, size_t height, size_t width );
/** Clones the content of a canvas, but only the actual relevant portion (i.e. dest.stride = src.width) */
FT_FUNC_ATTR void ft_canvas_clone( ft_canvas *dest, ft_canvas *src );
/** Blits the contents of a canvas onto another, at the given offset on the destination */
FT_FUNC_ATTR void ft_canvas_blit( ft_canvas *dest, ft_canvas *src, ssize_t ox, ssize_t oy );
/** Creates a canvas from a template
 * e.g. "{fg:red}red text{fg},\n{fg:yellow}yellow text on another line{fg}."
 */
FT_FUNC_ATTR void ft_canvas_from_template( ft_canvas *dest, const char *template );
/** Renders a canvas */
FT_FUNC_ATTR void ft_canvas_render( ft_canvas *canvas, Nob_String_Builder *sb );
/** Sets a cell on the canvas  */
FT_FUNC_ATTR void ft_canvas_set( ft_canvas *canvas, ssize_t x, ssize_t y, char c, ft_style style );

/** Add a fih definition to the tank's library */
FT_FUNC_ATTR void ft_fihtank_add_objdef( ft_fihtank *tank, const ft_objdef *def );
/** Loads a library file into a tank */
FT_FUNC_ATTR void ft_fihtank_loadlib_file( ft_fihtank *tank, const char *path );
/** Loads a folder of library files into a tank */
FT_FUNC_ATTR void ft_fihtank_loadlib_folder( ft_fihtank *tank, const char *path );
/** Creates and appends an instance of an object inside of the tank */
FT_FUNC_ATTR void ft_fihtank_objadd( ft_fihtank *tank, const ft_objdef *def, void *param );
/** Looks up and object definition from its name and type  */
const ft_objdef *ft_fihtank_objdef_lookup( ft_fihtank *tank, const char *name, ft_obj_type type );
/** Creates an object from its name and type, looking for it in the library */
FT_FUNC_ATTR void ft_fihtank_objadd_fromlib( ft_fihtank *tank, const char *name, ft_obj_type type, void *param );
/** Marks an object for deletion, and is to be removed after the current tick cycle */
FT_FUNC_ATTR void ft_fihtank_objdel( ft_fihtank *tank, void *obj );

FT_FUNC_ATTR noreturn void ft_panic( const char *fmt, ... );

typedef void(*ft_fih_init_proto)( ft_fihtank *tank );

#endif // FIHTANK_H
