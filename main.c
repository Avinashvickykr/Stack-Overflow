#include <stdint.h>

#define N_DUMMIES  32
#define TEST_K1     5
#define TEST_K2    40
#define TEST_K3   400

/* Cross-compiler NOINLINE */
#if defined(__TI_ARM_CLANG_COMPILER__) || defined(__GNUC__)
  #define NOINLINE __attribute__((noinline))
#else
  #define NOINLINE
  /* For TI ARM classic compiler, also do: */
  #pragma FUNC_CANNOT_INLINE(series_sum)
#endif

NOINLINE int series_sum(int k)
{
    volatile int dum[N_DUMMIES];
    int i;                              // C89-friendly
    for (i = 0; i < N_DUMMIES; ++i)     // fill so it's not optimized out
        dum[i] = i;

    if (k <= 1) return k;
    return k + series_sum(k - 1);
}

int main(void)
{
    volatile int r1, r2, r3;
    r1 = series_sum(TEST_K1);
    r2 = series_sum(TEST_K2);
    r3 = series_sum(TEST_K3);
    while (1) { }                       // stop here after debugging
}
