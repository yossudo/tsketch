
#include "tk/tkernel.h"


void yield(void)
{
    tk_rot_rdq(TPRI_RUN);
}
