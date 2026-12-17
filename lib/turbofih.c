#include "fihtank.h"
#include "lib/turbofih_fih.h"
#include "lib/bubble_particle.h"

// TODO: random colors
// TODO: add bubble pop (under/above-water) particle
// TODO: move bubble to separate file and add a way to create object from its name

void *turbofih_init( ft_fihtank *tank, void *init );
void turbofih_render( void *self, ft_fihtank *tank, ft_canvas *canvas );
void turbofih_tick( void *self, ft_fihtank *tank );
void turbofih_destroy( void *self, ft_fihtank *tank );

static const ft_fihdef turbofih_def = (ft_fihdef){
    .objdef = {
        .name = "turbofih",
        .type = FT_OBJ_FIH,
        .init = turbofih_init,
        .render = turbofih_render,
        .tick = turbofih_tick,
        .destroy = turbofih_destroy,
    },
    .spawn_weight = 1.0,        
};

static const char *turbofih_template = "{fg:red}>{fg:magenta}::{fg:yellow}<>";
static const char *turbofih_template_flipped = "{fg:yellow}<>{fg:magenta}::{fg:red}<";
static ft_canvas turbofih_canvas;
static ft_canvas turbofih_canvas_flipped;

float randfloat( void ) {
    return (float)random()/(float)0x80000000;
}

void *turbofih_init( ft_fihtank *tank, void* ) {
    turbofih *fih = (turbofih*)malloc(sizeof(turbofih));
    int flip = randfloat() < .5f;
    fih->x = flip ? -5.f : (float)tank->width+5.f;
    fih->y = randfloat()*randfloat() * (float)(tank->height-tank->skysize-1);
    fih->speed = (.2f + randfloat() * .5f) * (flip ? 1.f : -1.f);
    return fih;
}

void turbofih_render( void *self, ft_fihtank *tank, ft_canvas *canvas ) {
    turbofih *fih = (turbofih*)self;
    ft_canvas_blit(canvas, fih->speed > 0.f ? &turbofih_canvas : &turbofih_canvas_flipped, (ssize_t)(fih->x), (ssize_t)(fih->y) + (ssize_t)tank->skysize + 1);
}
    
void turbofih_tick( void *self, ft_fihtank *tank ) {
    turbofih *fih = (turbofih*)self;
    fih->x += fih->speed;
    if ((int)(fih->x) > (int)(tank->width) + 5.0 || (int)(fih->x)+(int)(turbofih_canvas.width) < -5.0) {
        ft_fihtank_objdel(tank, self);
        return;
    }
    if (randfloat() < .01f)
        ft_fihtank_objadd_fromlib(tank, "bubble", FT_OBJ_PARTICLE, &(bubble_obj_init){.x = fih->x + (fih->speed > 0 ? (float)turbofih_canvas.width-1.f : 0), .y = fih->y});
}

void turbofih_destroy( void *self, ft_fihtank* ) {
    free(self);
}

extern void obj_init( ft_fihtank *tank ) {
    ft_fihtank_add_objdef(tank, &turbofih_def.objdef);
    ft_canvas_from_template(&turbofih_canvas, turbofih_template);
    ft_canvas_from_template(&turbofih_canvas_flipped, turbofih_template_flipped);
}
