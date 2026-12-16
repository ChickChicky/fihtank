#include "fihtank.h"

// TODO: random colors
// TODO: add bubble pop (under/above-water) particle
// TODO: move bubble to separate file and add a way to create object from its name

typedef struct turbofih {
    float x, y;
    float speed;
} turbofih;

typedef struct bubble {
    float x, y;
    float t;
} bubble;

void *turbofih_init( ft_fihtank *tank, void* );
void turbofih_render( void *self, ft_fihtank *tank, ft_canvas *canvas );
void turbofih_tick( void *self, ft_fihtank *tank );

void *bubble_init( ft_fihtank *tank, void *init );
void bubble_render( void *self, ft_fihtank *tank, ft_canvas *canvas );
void bubble_tick( void *self, ft_fihtank *tank );

static const ft_fihdef turbofih_def = (const ft_fihdef){
    .objdef = {
        .name = "turbofih",
        .type = FT_OBJ_FIH,
        .init = turbofih_init,
        .render = turbofih_render,
        .tick = turbofih_tick,
    },
    .spawn_weight = 1.0,        
};

static const ft_objdef bubble_def = (const ft_objdef) {
    .name = "bubble",
    .type = FT_OBJ_PARTICLE,
    .init = bubble_init,
    .render = bubble_render,
    .tick = bubble_tick,
};

static const char *turbofih_template = "{fg:red}>{fg:magenta}::{fg:yellow}<>";
static const char *turbofih_template_flipped = "{fg:yellow}<>{fg:magenta}::{fg:red}<";
static ft_canvas turbofih_canvas;
static ft_canvas turbofih_canvas_flipped;

float randfloat( void ) {
    return (float)random()/(float)0x80000000;
}

void turbofih_render( void *self, ft_fihtank *tank, ft_canvas *canvas ) {
    turbofih *fih = (turbofih*)self;
    ft_canvas_blit(canvas, fih->speed > 0.f ? &turbofih_canvas : &turbofih_canvas_flipped, (ssize_t)(fih->x), (ssize_t)(fih->y) + (ssize_t)tank->skysize);
}
    
void turbofih_tick( void *self, ft_fihtank *tank ) {
    turbofih *fih = (turbofih*)self;
    fih->x += fih->speed;
    if ((int)(fih->x) > (int)(tank->width) + 5.0 || (int)(fih->x)+(int)(turbofih_canvas.width) < -5.0) {
        ft_fihtank_objdel(tank, self);
        free(self);
        return;
    }
    if (randfloat() < .01f)
        ft_fihtank_objadd(tank, bubble_def, self);
}

void *turbofih_init( ft_fihtank *tank, void* ) {
    turbofih *fih = (turbofih*)malloc(sizeof(turbofih));
    int flip = randfloat() < .5f;
    fih->x = flip ? -5.f : (float)tank->width+5.f;
    fih->y = (size_t)(randfloat()*(float)(tank->height-tank->skysize));
    fih->speed = (.2f + randfloat() * .5f) * (flip ? 1.f : -1.f);
    return fih;
}

void bubble_render( void *self, ft_fihtank *tank, ft_canvas *canvas ) {
    bubble *bub = (bubble*)self;
    ft_canvas_set(
        canvas, 
        (ssize_t)(bub->x), (ssize_t)(bub->y) + (ssize_t)tank->skysize, 
          bub->t >= 1.f ? 
            '.'
        : bub->t >= .7f ?
            '\''
        : bub->t >= .4f ?
            'o'
        : bub->t >= .3f ?
            'O'
        :
            '*',
        (ft_style){ 0, 
            .fg = (ft_color){
                .t = FT_COLOR_8BIT,
                .n = 6
            }
        }
    );
}
    
void bubble_tick( void *self, ft_fihtank *tank ) {
    bubble *bub = (bubble*)self;
    if ((bub->t -= .02f) <= 0.f || bub->y <= 0) {
        ft_fihtank_objdel(tank, self);
        free(self);
        return;
    }
    if (bub->t >= .4f)
        bub->y -= .1f;
}

void *bubble_init( ft_fihtank *, void *init ) {
    bubble *bub = (bubble*)malloc(sizeof(bubble));
    turbofih *fih = (turbofih*)init;
    bub->x = fih->x;
    bub->y = fih->y;
    bub->t = 1.f;
    return bub;
}

extern void fih_init( ft_fihtank *tank ) {
    ft_fihtank_add_fihdef(tank, turbofih_def);
    ft_canvas_from_template(&turbofih_canvas, turbofih_template);
    ft_canvas_from_template(&turbofih_canvas_flipped, turbofih_template_flipped);
}
