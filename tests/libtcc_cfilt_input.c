/* merged_cfilt_giant_test.c */
/* giant cfilt torture test */

#include <stdio.h>

/* ------------------------------------------------ */
/* typedef universe                                 */
/* ------------------------------------------------ */

typedef float F;
typedef const float CF;
typedef volatile float VF;

typedef F f32;
typedef f32 real32;
typedef const f32 cf32;
typedef volatile f32 vf32;

typedef F F1;
typedef F1 F2;
typedef F2 F3;

typedef CF CF1;
typedef VF VF1;

typedef f32 f32_alias;

/* arrays */

typedef F arr3[3];
typedef f32 vec3f[3];

/* function pointers */

typedef F (*FN3)(F,F,F);
typedef f32 (*func3)(f32,f32,f32);

/* structs */

typedef struct
{
    F x;
    F y;
    F z;
} V3;

typedef V3 Vec3;
typedef Vec3 VecAlias;

/* ------------------------------------------------ */
/* globals                                          */
/* ------------------------------------------------ */

F g1 = 1;
CF g2 = 2;
VF g3 = 3;

f32 g_scale = 2.0f;
f32 g_bias = 1.0f;

V3 gv = {1,2,3};
Vec3 g_vec = {1,2,3};

FN3 gfn;
func3 g_ptr;

/* ------------------------------------------------ */
/* VALID MATCHES                                    */
/* ------------------------------------------------ */

float match_basic(float a,float b,float c){ return a+b+c; }

F match_typedef(F a,F b,F c){ return a+b+c; }

F3 match_chain(F3 a,F3 b,F3 c){ return a+b+c; }

CF match_const_return(F a,F b,F c){ return a+b+c; }

VF match_volatile_return(F a,F b,F c){ return a+b+c; }

static float match_static(float a,float b,float c){ return a*b+c; }

inline float match_inline(float a,float b,float c){ return a*b*c; }

float match_global(float a,float b,float c){ return a+b+c+g1+g2+g3; }

float match_struct_use(float a,float b,float c){ return a+b+c+gv.x; }

/* prototype chaos */

float match_proto(float,float,float);
float match_proto(float a,float b,float c){ return a+b+c; }

/* parentheses */

float (match_paren)(float a,float b,float c){ return a+b+c; }

/* typedef params */

float match_typedef_params(F a,F1 b,F2 c){ return a+b+c; }

/* typedef args */

float match_typedef_args(f32 a,f32 b,f32 c){ return a+b+c; }

/* typedef return */

f32 match_typedef_return(float a,float b,float c){ return a+b+c; }

/* both */

f32 match_typedef_all(f32 a,f32 b,f32 c){ return a+b+c; }

/* const typedef */

float match_const_typedef(cf32 a,cf32 b,cf32 c){ return a+b+c; }

/* volatile typedef */

float match_volatile_typedef(vf32 a,vf32 b,vf32 c){ return a+b+c; }

/* nested typedef */

f32_alias match_nested_typedef(f32_alias a,f32_alias b,f32_alias c)
{
    return a+b+c;
}

/* using globals */

float match_global_use(float a,float b,float c)
{
    return a+b+c+g_scale+g_bias;
}

/* struct access */

float match_struct(float a,float b,float c)
{
    return a + g_vec.x + b + c;
}

/* redeclaration */

float match_redeclare(float,float,float);
extern float match_redeclare(float,float,float);
float match_redeclare(float a,float b,float c){ return a+b+c; }

/* K&R */

float match_knr(a,b,c)
float a;
float b;
float c;
{
    return a+b+c;
}

/* conditional */

#if 1
float match_ifdef(float a,float b,float c){ return a+b+c; }
#endif

/* wrapper */

float wrapper(float a,float b,float c)
{
    {
        float t = a+b;
        t += c;
    }
    return match_basic(a,b,c);
}

/* ------------------------------------------------ */
/* MACRO GENERATED                                  */
/* ------------------------------------------------ */

#define GEN_MATCH(name) \
float match_##name(float a,float b,float c){ return a+b+c; }

GEN_MATCH(macro1)
GEN_MATCH(macro2)
GEN_MATCH(macro3)

#define MAKE_MATCH(name) \
float match_##name(float a,float b,float c){return a+b+c;}

MAKE_MATCH(macro_a)
MAKE_MATCH(macro_b)
MAKE_MATCH(macro_c)

#define MRET float
#define MPARAM float

MRET match_macro_nested(MPARAM a,MPARAM b,MPARAM c)
{
    return a+b+c;
}

/* ------------------------------------------------ */
/* TRAPS                                            */
/* ------------------------------------------------ */

/* pointer */

float trap_ptr(float *a,float b,float c){ return *a+b+c; }

/* const pointer */

float trap_const_ptr(const float *a,float b,float c){ return *a+b+c; }

/* array */

float trap_array(float a,float b,float c[3]){ return a+b+c[0]; }

/* typedef array */

float trap_typedef_array(arr3 a,float b,float c){ return a[0]+b+c; }

/* struct */

float trap_struct(V3 v,float b,float c){ return v.x+b+c; }

/* struct typedef */

float trap_struct_arg(Vec3 v,f32 b,f32 c){ return v.x + b + c; }

/* fn pointer */

float trap_fn(FN3 fn,float a,float b){ return fn(a,b,0); }

float trap_fnptr(func3 fn,float a,float b){ return fn(a,b,0); }

/* wrong return */

double trap_return(float a,float b,float c){ return a+b+c; }

/* wrong arity */

float trap_two(float a,float b){ return a+b; }

float trap_four(float a,float b,float c,float d){ return a+b+c+d; }

/* typedef array */

float match_array(vec3f v,float b,float c){ return v[0]+b+c; }

/* pointer */

float match_pointer(f32 *a,f32 b,f32 c){ return *a+b+c; }

/* ------------------------------------------------ */
/* other noise                                      */
/* ------------------------------------------------ */

float helper(float a){ return a*a; }

int helper_int(int a,int b,int c){ return a+b+c; }

static void helper_void(void){}

float add(float a,float b,float c){ return a+b+c; }

/* shadow */

float noise_shadow(float x)
{
    float match_fake = 0;
    return match_fake + x;
}

/* ------------------------------------------------ */
/* function pointers                                */
/* ------------------------------------------------ */

float (*ptr_to_match)(float,float,float) = match_basic;

float (*table2[])(float,float,float) =
{
    match_basic,
    match_typedef,
    match_struct_use
};

/* ------------------------------------------------ */
/* main                                             */
/* ------------------------------------------------ */

int main()
{
    float r = 0;

    r += match_basic(1,2,3);
    r += match_typedef(1,2,3);
    r += match_struct_use(1,2,3);

    printf("%f\n", r);

    return 0;
}
