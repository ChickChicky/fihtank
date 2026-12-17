#include "fihtank.h"
#include "lib/goldfih_fih.h"
#include "lib/bubble_particle.h"

// TODO: random colors
// TODO: add bubble pop (under/above-water) particle
// TODO: move bubble to separate file and add a way to create object from its name

void *goldfih_init( ft_fihtank *tank, void *init );
void goldfih_render( void *self, ft_fihtank *tank, ft_canvas *canvas );
void goldfih_tick( void *self, ft_fihtank *tank );
void goldfih_destroy( void *self, ft_fihtank *tank );

static const ft_fihdef goldfih_def = (ft_fihdef){
    .objdef = {
        .name = "goldfih",
        .type = FT_OBJ_FIH,
        .init = goldfih_init,
        .render = goldfih_render,
        .tick = goldfih_tick,
        .destroy = goldfih_destroy,
    },
    .spawn_weight = 0.7, 
};

static const char *goldfih_template = "{fg:red}>{fg:yellow}<^>";
static const char *goldfih_template_flipped = "{fg:yellow}<^>{fg:red}<";
static ft_canvas goldfih_canvas;
static ft_canvas goldfih_canvas_flipped;

float randfloat( void ) {
    return (float)random()/(float)0x80000000;
}

void *goldfih_init( ft_fihtank *tank, void* ) {
    goldfih *fih = (goldfih*)malloc(sizeof(goldfih));
    int flip = randfloat() < .5f;
    fih->x = flip ? -5.f : (float)tank->width+5.f;
    fih->y = randfloat()*randfloat() * (float)(tank->height-tank->skysize-1);
    fih->speed = (.2f + randfloat() * .5f) * (flip ? 1.f : -1.f);
    return fih;
}

void goldfih_render( void *self, ft_fihtank *tank, ft_canvas *canvas ) {
    goldfih *fih = (goldfih*)self;
    ft_canvas_blit(canvas, fih->speed > 0.f ? &goldfih_canvas : &goldfih_canvas_flipped, (ssize_t)(fih->x), (ssize_t)(fih->y) + (ssize_t)tank->skysize + 1);
}
    
void goldfih_tick( void *self, ft_fihtank *tank ) {
    goldfih *fih = (goldfih*)self;
    fih->x += fih->speed;
    if ((int)(fih->x) > (int)(tank->width) + 5.0 || (int)(fih->x)+(int)(goldfih_canvas.width) < -5.0) {
        ft_fihtank_objdel(tank, self);
        return;
    }
    if (randfloat() < .01f)
        ft_fihtank_objadd_fromlib(tank, "bubble", FT_OBJ_PARTICLE, &(bubble_obj_init){.x = fih->x + (fih->speed > 0 ? (float)goldfih_canvas.width-1.f : 0), .y = fih->y});
}

void goldfih_destroy( void *self, ft_fihtank* ) {
    free(self);
}

extern void obj_init( ft_fihtank *tank ) {
    ft_fihtank_add_objdef(tank, &goldfih_def.objdef);
    ft_canvas_from_template(&goldfih_canvas, goldfih_template);
    ft_canvas_from_template(&goldfih_canvas_flipped, goldfih_template_flipped);
}
