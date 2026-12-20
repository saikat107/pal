#include "pal.h"
#include <stddef.h>
#include <stdint.h>

/* A ghost step in the initializer of a compound literal under `sizeof`: C
 * evaluates none of it, but PAL hoists the literal and runs the step, so
 * the `if` join after it keeps main's frame and the false `*p == 1` is
 * rejected (#610, #630). */
int32_t sizeof_ghost_write_bad(int32_t *p, int32_t x)
    _requires(*p == 0)
    _ensures(*p == 1)
{
    int32_t r = 0;
    size_t n = sizeof(&(int32_t){ (_ghost_stmt(int32_t_write $(p) 1l), 0) });
    if (x > 0)
        _ensures(r >= 0)
    {
        r = 1;
    }
    return r + (int32_t)(n - n);
}
