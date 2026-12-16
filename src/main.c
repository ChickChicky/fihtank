#include "fihtank.h"

#include <stdlib.h>
#include <sys/ioctl.h>
#include <unistd.h>

static const size_t target_population = 8;

float randfloat( void ) {
    return (float)random()/(float)0x80000000;
}

void reset( void ) {
    printf("\x1b[?1049l");
}

static void handle_sigint( int ) {
    reset();
    exit(0);
}

int main( int argc, const char **argv ) {
    ft_fihtank tank = {0};
        tank.skysize = 4;
    ft_canvas canvas = {0};

    struct winsize winsize;
    Nob_String_Builder sb = {0};

    const char *progname = *argv;
    nob_shift_args(&argc, &argv);

    if (argc == 0) {
        printf("Usage: %s <path/to/lib...>\n", progname);
        return 1;
    }

    while (argc > 0) {
        if (*argv[0] != '-')
            ft_fihtank_loadlib_folder(&tank, *argv);
        nob_shift_args(&argc, &argv);
    }
    
    printf("\x1b[?1049h");
    atexit(reset);
    signal(SIGINT, handle_sigint);
    
    for (;;) {
        ioctl(STDOUT_FILENO, TIOCGWINSZ, &winsize);

        size_t width = (size_t)winsize.ws_col;
        size_t height = (size_t)winsize.ws_row;

        tank.width = width;
        tank.height = height;
        
        if (canvas.width != width || canvas.height != height) {
            canvas = (ft_canvas){
                .cells = malloc(width*height * sizeof(*canvas.cells)),
                .width = width,
                .height = height,
                .stride = width
            };
        }
        else {
            for (size_t y = 0; y < canvas.height; ++y) {
                for (size_t x = 0; x < canvas.stride; ++x) {
                    canvas.cells[x+y*canvas.stride] = (ft_cell){0};
                }
            }
        }
        
        for (size_t i = 0; i < tank.objects.count; ++i)
            tank.objects.items[i].d.render(tank.objects.items[i].o, &tank, &canvas);
        
        {
            ft_cell *row = canvas.cells + tank.skysize*canvas.stride;
            ft_style style = (ft_style){0};
                style.fg.t = FT_COLOR_8BIT;
                style.fg.n = 4;
            for (size_t x = 0; x < canvas.width; ++x) {
                row[x].c = '~';
                row[x].s = style;
            }
        }
        
        sb.count = 0;
        ft_canvas_render(&canvas, &sb);
        nob_sb_append(&sb, '\0');
        printf("\x1b[H%s", sb.items);
        fflush(stdout);

        for (ft_obj *obj = tank.objects.items; obj < tank.objects.items+tank.objects.count; ++obj) {
            void *instance = obj->o;
            obj->d.tick(instance, &tank);
            if (obj->o != instance)
                obj--;
        }

        size_t population = 0;
        for (size_t i = 0; i < tank.objects.count; ++i) {
            if (tank.objects.items[i].d.type == FT_OBJ_FIH)
                population++;
        }
        while (population < target_population) {
            float weights = 0.f;
            for (size_t i = 0; i < tank.lib.count; ++i)
                weights += tank.lib.items[i].spawn_weight;
            float target = randfloat() * weights;
            for (size_t i = 0; i < tank.lib.count; ++i) {
                target -= tank.lib.items[i].spawn_weight;
                if (target <= 0.f) {
                    ft_fihtank_objadd(&tank, tank.lib.items[i].objdef, NULL);
                    break;
                }
            }
            population++;
        }

        usleep(20000);
    }

    return 0;
}
