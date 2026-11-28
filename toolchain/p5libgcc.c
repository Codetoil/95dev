/* P5-safe replacements for libgcc helpers that the distro's i686 libgcc builds with CMOV/FCMOV.
 *
 * libgcc is part of GCC, not mingw-w64, so build-sysroot.sh cannot rebuild it. Instead it
 * copies the host GCC's libgcc.a into <sysroot>/lib/ and replaces the members named below
 * with P5 builds of this file (compiled once per member, with -DL_<member>). The toolchain's
 * -B<sysroot>/lib/ makes GCC link that copy instead of its own. libgcc.a has one function per
 * member (_powisf2.o etc.), so replacing a member replaces exactly that function.
 *
 * __powisf2 / __powidf2 / __powixf2 back x**n with an integer n (e.g. __builtin_powi, or pow()
 * with an integer exponent under -ffast-math). Same algorithm as libgcc2.c: square-and-multiply
 * on |n|, then the reciprocal for negative n.
 *
 * Not covered yet: the float -> 64-bit/unsigned conversion helpers (_fixdfdi.o, _fixsfdi.o,
 * _fixunsdfsi.o, _fixunssfsi.o, ...); build-sysroot.sh lists the libgcc members that still
 * contain P6-only instructions, and check-p5 catches them if they are linked. */

#if defined(L_powisf2) + defined(L_powidf2) + defined(L_powixf2) != 1
#error "compile with exactly one of -DL_powisf2, -DL_powidf2, -DL_powixf2"
#endif

#define DEFINE_POWI(name, type)                                   \
    type name(type x, int m)                                      \
    {                                                             \
        unsigned int n = m < 0 ? 0u - (unsigned int)m : (unsigned int)m; \
        type y = (n & 1u) ? x : (type)1;                          \
        while (n >>= 1) {                                         \
            x = x * x;                                            \
            if (n & 1u)                                           \
                y = y * x;                                        \
        }                                                         \
        return m < 0 ? (type)1 / y : y;                           \
    }

#ifdef L_powisf2
float __powisf2(float x, int m);
DEFINE_POWI(__powisf2, float)
#endif
#ifdef L_powidf2
double __powidf2(double x, int m);
DEFINE_POWI(__powidf2, double)
#endif
#ifdef L_powixf2
long double __powixf2(long double x, int m);
DEFINE_POWI(__powixf2, long double)
#endif
