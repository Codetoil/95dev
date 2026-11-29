/* Code for math functions that the CRTDLL import library only exports as DATA.
 *
 * mingw-w64's lib32/crtdll.def.in marks asin, atan, atan2, cos, exp, fabs and ldexp as DATA,
 * so libcrtdll.a has an __imp_ pointer for them but no call stub. libmsvcrt_common and
 * libmingwex supply code for atan2, cos, exp, fabs and ldexp; nothing supplies asin or atan.
 * A plain call to asin()/atan() then links as an auto-imported *data* reference: the runtime
 * pseudo-relocation rewrites the call to point into the import table (crash on first call),
 * and processing that relocation runs the CRT's CMOV in _mark_section_writable (#UD on a P5
 * before main() runs).
 *
 * build-sysroot.sh compiles this file with -march=pentium -fno-builtin and adds it to the
 * sysroot's libmingwex.a, which the link line searches before libcrtdll.a.
 *
 * atan2 comes from libmsvcrt_common (x87 FPATAN), so both are accurate to the FPU's result. */
#include <math.h>

double atan(double x)
{
    return atan2(x, 1.0);
}

/* asin(x) = atan2(x, sqrt(1 - x^2)); (1 - x)(1 + x) avoids cancellation near |x| = 1.
 * |x| > 1 gives sqrt(negative) = NaN, so the result is NaN as required; asin(+-1) = +-pi/2;
 * asin(-0) = -0. */
double asin(double x)
{
    return atan2(x, sqrt((1.0 - x) * (1.0 + x)));
}
