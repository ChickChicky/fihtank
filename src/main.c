#include "fihtank.h"

#include <stdlib.h>
#include <sys/ioctl.h>
#include <unistd.h>

static const size_t target_population = 8;
static uint32_t static_seed;

float randfloat( void ) {
    return (float)random()/(float)0x80000000;
}

void cleanup( void ) {
    printf("\x1b[?1049l");
}

static void handle_sigint( int ) {
    exit(0);
}

void xorshift32(uint32_t* state) {
	*state ^= *state << 13;
	*state ^= *state >> 17;
	*state ^= *state << 5;
}

int main( int argc, const char **argv ) {
    srand(time(NULL));
    static_seed = random();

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
    atexit(cleanup);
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
        
        // ocean line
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
        // waves
        {
            ft_cell *row = canvas.cells + (tank.skysize+1)*canvas.stride;
            ft_style style = (ft_style){0};
                style.fg.t = FT_COLOR_8BIT;
                style.fg.n = 4;
            uint32_t state = static_seed ^ 0xe559e630;
            
            for (size_t start = 0; start < tank.width;) {
                xorshift32(&state);
                start += (size_t)state & 0x7;
                xorshift32(&state);
                size_t count = state & 0x7;
                for (size_t x = start; x < start+count && x < canvas.width; ++x) {
                    row[x].c = '~';
                    row[x].s = style;
                }
            }
            
            row += canvas.stride;
            state = static_seed ^ 0xbd8a3a82;
            for (size_t start = 0; start < tank.width;) {
                xorshift32(&state);
                start += (size_t)state & 0xF;
                xorshift32(&state);
                size_t count = state & 0x3;
                for (size_t x = start; x < start+count && x < canvas.width; ++x) {
                    row[x].c = '~';
                    row[x].s = style;
                }
            }
        }

        for (ft_obj *obj = tank.objects.items; obj < tank.objects.items+tank.objects.count; ++obj) {
            if ((obj->flags & FT_OBJ_FLAGS_DELETE) == 0 && obj->def != NULL && obj->obj != NULL)
                obj->def->render(obj->obj, &tank, &canvas);
        }
        
        sb.count = 0;
        ft_canvas_render(&canvas, &sb);
        nob_sb_append(&sb, '\0');
        printf("\x1b[H%s", sb.items);
        fflush(stdout);

        for (ft_obj *obj = tank.objects.items; obj < tank.objects.items+tank.objects.count; ++obj) {
            if ((obj->flags & FT_OBJ_FLAGS_DELETE) == 0 && obj->def != NULL && obj->obj != NULL)
                obj->def->tick(obj->obj, &tank);
        }

        // TODO: Optimize for multiple sequential deletes
        for (ft_obj *obj = tank.objects.items; obj < tank.objects.items+tank.objects.count; ++obj) {
            if ((obj->flags & FT_OBJ_FLAGS_DELETE) != 0) {
                memcpy(obj, obj+1, (size_t)(tank.objects.items+tank.objects.count) - (size_t)(obj+1));
                tank.objects.count--;
            }
        }

        size_t population = 0;
        for (ft_obj *obj = tank.objects.items; obj < tank.objects.items+tank.objects.count; ++obj) {
            if ((obj->flags & FT_OBJ_FLAGS_DELETE) == 0 && obj->def != NULL && obj->obj != NULL && obj->def->type == FT_OBJ_FIH)
                population++;
        }
        while (population < target_population) {
            float weights = 0.f;
            for (size_t i = 0; i < tank.lib.count; ++i) {
                if (tank.lib.items[i]->type == FT_OBJ_FIH)
                    weights += ((ft_fihdef*)tank.lib.items[i])->spawn_weight;
            }
            float target = randfloat() * weights;
            for (size_t i = 0; i < tank.lib.count; ++i) {
                if (tank.lib.items[i]->type == FT_OBJ_FIH) {
                    target -= ((ft_fihdef*)tank.lib.items[i])->spawn_weight;
                    if (target <= 0.f) {
                        ft_fihtank_objadd(&tank, tank.lib.items[i], NULL);
                        break;
                    }
                }
            }
            population++;
        }

        usleep(20000);
    }

    return 0;
}
