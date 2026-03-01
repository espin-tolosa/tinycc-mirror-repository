/* cfilt_typedef_test.c */

#include <stdio.h>

/* -------------------------------------------------- */
/* typedefs                                           */
/* -------------------------------------------------- */

typedef float f32;
typedef float real;
typedef const float cfloat;
typedef volatile float vfloat;

/* -------------------------------------------------- */
/* SHOULD MATCH                                       */
/* -------------------------------------------------- */

float math_plain(float a,float b,float c)
{
    return a+b+c;
}

typedef float vec3f[3];

typedef float (*math_func3)(float,float,float);

/* nested typedef */

typedef f32 f32_alias;

/* struct typedef */

typedef struct
{
    float x;
    float y;
    float z;
} Vec3;

/* -------------------------------------------------- */
/* globals                                            */
/* -------------------------------------------------- */

float g_scale = 2.0f;
f32 g_bias = 1.0f;

Vec3 g_vec = {1,2,3};

math_func3 g_func_ptr;

/* typedef arguments */

float math_typedef_args(f32 a,f32 b,f32 c)
{
    return a+b+c;
}

/* typedef return */

f32 math_typedef_return(float a,float b,float c)
{
    return a+b+c;
}

/* both typedef */

f32 math_typedef_all(f32 a,f32 b,f32 c)
{
    return a+b+c;
}

/* const typedef */

float math_const_typedef(cfloat a,cfloat b,cfloat c)
{
    return a+b+c;
}

/* volatile typedef */

float math_volatile_typedef(vfloat a,vfloat b,vfloat c)
{
    return a+b+c;
}

/* nested typedef */

f32_alias math_nested_typedef(f32_alias a,f32_alias b,f32_alias c)
{
    return a+b+c;
}

/* using globals */

float math_global_use(float a,float b,float c)
{
    return a+b+c+g_scale+g_bias;
}

/* struct access */

float math_struct(float a,float b,float c)
{
    return a + g_vec.x + b + c;
}

/* static */

static float math_static(float a,float b,float c)
{
    return a*b+c;
}

/* inline */

inline float math_inline(float a,float b,float c)
{
    return a*b*c;
}

/* prototype + definition */

float math_proto(float,float,float);

float math_proto(float a,float b,float c)
{
    return a+b+c;
}

/* -------------------------------------------------- */
/* SHOULD NOT MATCH                                   */
/* -------------------------------------------------- */

/* typedef array */

float math_array(vec3f v,float b,float c)
{
    return v[0]+b+c;
}

/* pointer */

float math_pointer(f32 *a,f32 b,f32 c)
{
    return *a+b+c;
}

/* wrong return */

double math_wrong_return(f32 a,f32 b,f32 c)
{
    return a+b+c;
}

/* wrong argument count */

float math_two(f32 a,f32 b)
{
    return a+b;
}

/* struct arg */

float math_struct_arg(Vec3 v,f32 b,f32 c)
{
    return v.x + b + c;
}

/* function pointer */

float math_func_ptr_arg(math_func3 fn,f32 a,f32 b)
{
    return fn(a,b,0);
}

/* const pointer */

float math_const_ptr(const f32 *a,f32 b,f32 c)
{
    return *a+b+c;
}

/* -------------------------------------------------- */
/* other noise                                        */
/* -------------------------------------------------- */

float helper(float a)
{
    return a*a;
}

int helper_int(int a,int b,int c)
{
    return a+b+c;
}

static void helper_void(void)
{
}

/* not prefixed */

float add(float a,float b,float c)
{
    return a+b+c;
}

/* -------------------------------------------------- */
/* function pointers                                  */
/* -------------------------------------------------- */

math_func3 table[] =
{
    math_plain,
    math_typedef_args,
    math_typedef_all
};

/* cfilt_extreme_test.c */

/* ------------------------------------------------ */
/* typedef hell                                     */
/* ------------------------------------------------ */

typedef float f32;
typedef f32 real32;
typedef const f32 cf32;
typedef volatile f32 vf32;

typedef f32 vec3[3];

typedef f32 (*func3)(f32,f32,f32);

typedef Vec3 VecAlias;

/* ------------------------------------------------ */
/* globals                                          */
/* ------------------------------------------------ */

f32 g_a = 1;
cf32 g_b = 2;
vf32 g_c = 3;

func3 g_ptr;

/* ------------------------------------------------ */
/* valid matches                                    */
/* ------------------------------------------------ */

float math_basic(float a,float b,float c)
{
    return a+b+c;
}

float math_typedef(real32 a,real32 b,real32 c)
{
    return a+b+c;
}

f32 math_return_typedef(float a,float b,float c)
{
    return a+b+c;
}

cf32 math_const_return(f32 a,f32 b,f32 c)
{
    return a+b+c;
}

vf32 math_volatile_return(f32 a,f32 b,f32 c)
{
    return a+b+c;
}

/* typedef parameters */

float math_typedef_chain(f32 a,real32 b,cf32 c)
{
    return a+b+c;
}

/* struct usage but correct params */

float math_struct_use(float a,float b,float c)
{
    return a + b + c + g_vec.x;
}

/* ------------------------------------------------ */
/* macro generated matches                          */
/* ------------------------------------------------ */

#define GEN_MATH(NAME) \
float math_##NAME(float a,float b,float c) \
{ \
    return a+b+c; \
}

GEN_MATH(macro1)
GEN_MATH(macro2)
GEN_MATH(macro3)

/* ------------------------------------------------ */
/* traps that must NOT match                        */
/* ------------------------------------------------ */

/* pointer */

float trap_ptr(float *a,float b,float c)
{
    return *a+b+c;
}

/* const pointer */

float trap_const_ptr(const float *a,float b,float c)
{
    return *a+b+c;
}

/* array */

float trap_array(float a,float b,float c[3])
{
    return a+b+c[0];
}

/* wrong return */

double trap_return(float a,float b,float c)
{
    return a+b+c;
}

/* wrong count */

float trap_two(float a,float b)
{
    return a+b;
}

float trap_four(float a,float b,float c,float d)
{
    return a+b+c+d;
}

/* struct parameter */

float trap_struct(Vec3 v,float b,float c)
{
    return v.x+b+c;
}

/* function pointer */

float trap_fnptr(func3 fn,float a,float b)
{
    return fn(a,b,0);
}

/* typedef array */

float trap_typedef_array(vec3 v,float b,float c)
{
    return v[0]+b+c;
}

/* ------------------------------------------------ */
/* tricky declarations                              */
/* ------------------------------------------------ */

/* pointer to matching function */

float (*ptr_to_math)(float,float,float) = math_basic;

/* array of pointers */

float (*table2[])(float,float,float) =
{
    math_basic,
    math_typedef,
    math_struct_use
};

/* ------------------------------------------------ */
/* local shadowing                                  */
/* ------------------------------------------------ */

float noise_shadow(float x)
{
    float math_fake = 0;
    return math_fake + x;
}

/* ------------------------------------------------ */
/* nested scope                                     */
/* ------------------------------------------------ */

float wrapper(float a,float b,float c)
{
    {
        float t = a+b;
        t += c;
    }

    return math_basic(a,b,c);
}

/* ------------------------------------------------ */
/* main                                             */
/* ------------------------------------------------ */

int main()
{
    float r = 0;

    r += math_basic(1,2,3);
    r += math_typedef(1,2,3);
    r += math_struct_use(1,2,3);

    printf("%f\n", r);

    return 0;
}
