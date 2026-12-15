#include "fihtank.h"

typedef struct turbofih {
    float x, y;
    float speed;
} turbofih;

// TODO: random colors

static const char *turbofih_template = "{fg:red}>{fg:magenta}::{fg:yellow}<>";
static const char *turbofih_template_flipped = "{fg:yellow}<>{fg:magenta}::{fg:red}<";
static ft_canvas turbofih_canvas;
static ft_canvas turbofih_canvas_flipped;

float randfloat( void ) {
    return (float)random()/(float)0x80000000;
}

void turbofih_render( void *self, ft_fihtank *tank, ft_canvas *canvas ) {
    turbofih *fih = (turbofih*)self;
    ft_canvas_blit(canvas, fih->speed > 0.f ? &turbofih_canvas : &turbofih_canvas_flipped, (int)(fih->x), (int)(fih->y) + (int)tank->skysize);
}
    
void turbofih_tick( void *self, ft_fihtank *tank ) {
    turbofih *fih = (turbofih*)self;
    fih->x += fih->speed;
    if ((int)(fih->x) > (int)(tank->width) + 5.0 || (int)(fih->x)+(int)(turbofih_canvas.width) < -5.0)
        ft_fihtank_objdel(tank, self);
}

void *turbofih_init( ft_fihtank *tank, void* ) {
    turbofih *fih = (turbofih*)malloc(sizeof(turbofih));
    int flip = randfloat() < .5f;
    fih->x = flip ? -5.f : (float)tank->width+5.f;
    fih->y = (size_t)(randfloat()*(float)(tank->height-tank->skysize));
    fih->speed = (.2f + randfloat() * .5f) * (flip ? 1.f : -1.f);
    return fih;
}

extern void fih_init( ft_fihtank *tank ) {
    ft_fihtank_add_fihdef(tank, (ft_fihdef){
        .objdef = {
            .name = "turbofih",
            .init = turbofih_init,
            .render = turbofih_render,
            .tick = turbofih_tick,
        },
        .spawn_weight = 1.0,        
    });
    ft_canvas_from_template(&turbofih_canvas, turbofih_template);
    ft_canvas_from_template(&turbofih_canvas_flipped, turbofih_template_flipped);
}
