/* merged_cfilt_ptr_test.c */
/* pointer-based cfilt torture test */

#include <stdio.h>

/* ------------------------------------------------ */
/* typedef universe                                 */
/* ------------------------------------------------ */

typedef float F;
typedef void  V;

typedef const float CF;
typedef volatile float VF;

typedef F f32;
typedef const f32 cf32;
typedef volatile f32 vf32;

typedef F F1;
typedef F1 F2;
typedef F2 F3;

typedef void V1;
typedef V1 V2;

/* pointer typedefs */

typedef float *pf32;
typedef const float *cpf32;
typedef void *pvoid;

typedef pf32 pf32_alias;
typedef cpf32 cpf32_alias;

typedef float arr3[3];
typedef float (*fn_bad)(float,float,float);

/* structs */

typedef struct { float x,y,z; } V3;

/* ------------------------------------------------ */
/* VALID MATCHES                                    */
/* ------------------------------------------------ */

void match_basic(float *t, float *y, int size, void *dst) {}

void match_typedef(pf32 t, pf32 y, int size, pvoid dst) {}

void match_const(const float *t, const float *y, int size, void *dst) {}

void match_mixed(const float *t, float *y, int size, void *dst) {}

void match_typedef_chain(F *t, F1 *y, int size, V *dst) {}

void match_nested_typedef(pf32_alias t, cpf32_alias y, int size, V2 *dst) {}

static void match_static(float *t, float *y, int size, void *dst) {}

inline void match_inline(float *t, float *y, int size, void *dst) {}

void (match_paren)(float *t, float *y, int size, void *dst) {}

void match_proto(float*, float*, int, void*);
void match_proto(float *t, float *y, int size, void *dst) {}

void match_array_decay(float t[3], float y[3], int size, void *dst) {}

void match_array_typedef(arr3 t, arr3 y, int size, void *dst) {}

void match_void_typedef(float *t, float *y, int size, V *dst) {}

#if 1
void match_ifdef(float *t, float *y, int size, void *dst) {}
#endif

#define GEN(name) \
void match_##name(float *t, float *y, int size, void *dst) {}

GEN(macro1)
GEN(macro2)

#define P float *
#define D void *

void match_macro_types(P t, P y, int size, D dst) {}

/* ------------------------------------------------ */
/* TRAPS (must NOT match)                           */
/* ------------------------------------------------ */

/* wrong return */

int trap_return(float *t, float *y, int size, void *dst) {return 0;}

float trap_return2(float *t, float *y, int size, void *dst) { return 0; }

/* wrong arity */

void trap_3args(float *t, float *y, int size) {}

void trap_5args(float *t, float *y, int size, void *dst, int extra) {}

/* wrong pointer target */

void trap_int_ptr(int *t, float *y, int size, void *dst) {}

void trap_double_ptr(double *t, float *y, int size, void *dst) {}

void trap_mixed_ptr(float *t, int *y, int size, void *dst) {}

/* wrong dst */

void trap_dst_float(float *t, float *y, int size, float *dst) {}

void trap_dst_int(float *t, float *y, int size, int *dst) {}

/* double pointer */

void trap_double_ptr2(float **t, float *y, int size, void *dst) {}

void trap_double_ptr3(float *t, float **y, int size, void *dst) {}

/* pointer to pointer void */

void trap_void_double(void **dst, float *y, int size, float *t) {}

/* array of pointers (should fail) */

void trap_ptr_array(float *t[3], float *y, int size, void *dst) {}

/* function pointer */

void trap_fn(fn_bad f, float *y, int size, void *dst) {}

/* struct */

void trap_struct(V3 v, float *y, int size, void *dst) {}

/* const mismatch (should PASS ideally, but depends on policy) */

void match_const_mismatch(float *t, const float *y, int size, void *dst) {}

/* reordered */

void match_reorder(float *y, float *t, int size, void *dst) {}

/* name collision noise */

float match_fake = 0;

/* ------------------------------------------------ */
/* FUNCTION POINTERS (must NOT match)               */
/* ------------------------------------------------ */

void (*fn_ptr)(float*,float*,int,void*) = match_basic;

void (*table[])(float*,float*,int,void*) =
{
    match_basic,
    match_typedef
};

/* ------------------------------------------------ */
/* OTHER NOISE                                      */
/* ------------------------------------------------ */

float helper(float x) { return x*x; }

int helper_int(int a,int b,int c) { return a+b+c; }

static void helper_void(void) {}

void unrelated(float *t) {}

void also_noise(int *x, int y) {}

/* ------------------------------------------------ */
/* MAIN                                             */
/* ------------------------------------------------ */

int main(void)
{
    float data[4] = {1,2,3,4};
    float out[4];

    match_basic(data, data, 4, out);
    match_typedef(data, data, 4, out);

    printf("ok\n");
    return 0;
}
