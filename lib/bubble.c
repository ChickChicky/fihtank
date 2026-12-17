#include "fihtank.h"
#include "lib/bubble_particle.h"

#include <math.h>

void *bubble_init( ft_fihtank *tank, void *init );
void bubble_render( void *self, ft_fihtank *tank, ft_canvas *canvas );
void bubble_tick( void *self, ft_fihtank *tank );
void bubble_destroy( void *self, ft_fihtank *tank );

static const ft_objdef bubble_def = (ft_objdef) {
    .name = "bubble",
    .type = FT_OBJ_PARTICLE,
    .init = bubble_init,
    .render = bubble_render,
    .tick = bubble_tick,
    .destroy = bubble_destroy
};

void *bubble_init( ft_fihtank *, void *init ) {
    bubble *bub = (bubble*)malloc(sizeof(bubble));
    if (init == NULL)
        return NULL;
    bub->x = ((bubble_obj_init*)init)->x;
    bub->y = ((bubble_obj_init*)init)->y;
    bub->t = 1.1f;
    return bub;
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
        : bub->t >= .1f ?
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
    if ((bub->t -= .015f) <= 0.f || bub->y <= 0) {
        ft_fihtank_objdel(tank, self);
        return;
    }
    if (bub->t >= .1f)
        bub->y -= .07f + sqrtf(bub->y)/20.f;
    if (bub->y < 0.f)
        bub->y = 0.f;
}

void bubble_destroy( void *self, ft_fihtank* ) {
    free(self);
}

extern void obj_init( ft_fihtank *tank ) {
    ft_fihtank_add_objdef(tank, &bubble_def);
}
