/* cfilt_apocalypse_test.c */

#include <stdio.h>

/* ------------------------------------------------ */
/* typedef madness                                  */
/* ------------------------------------------------ */

typedef float F;
typedef const float CF;
typedef volatile float VF;

typedef F F1;
typedef F1 F2;
typedef F2 F3;

typedef CF CF1;
typedef VF VF1;

typedef F (*FN3)(F,F,F);

typedef struct
{
    F x;
    F y;
    F z;
} V3;

typedef F arr3[3];
typedef F (*FNRET)(F,F,F);

/* ------------------------------------------------ */
/* globals                                          */
/* ------------------------------------------------ */

F g1 = 1;
CF g2 = 2;
VF g3 = 3;

V3 gv = {1,2,3};

FN3 gfn;

/* ------------------------------------------------ */
/* correct matches                                  */
/* ------------------------------------------------ */

float math_basic(float a,float b,float c){ return a+b+c; }

F math_typedef(F a,F b,F c){ return a+b+c; }

F3 math_chain(F3 a,F3 b,F3 c){ return a+b+c; }

CF math_const_return(F a,F b,F c){ return a+b+c; }

VF math_volatile_return(F a,F b,F c){ return a+b+c; }

static float math_static(float a,float b,float c){ return a*b+c; }

inline float math_inline(float a,float b,float c){ return a*b*c; }

float math_global(float a,float b,float c){ return a+b+c+g1+g2+g3; }

float math_struct_use(float a,float b,float c){ return a+b+c+gv.x; }

/* prototype chaos */

float math_proto(float,float,float);
float math_proto(float a,float b,float c){ return a+b+c; }

/* parentheses madness */

float (math_paren)(float a,float b,float c){ return a+b+c; }

/* typedef parameters */

float math_typedef_params(F a,F1 b,F2 c){ return a+b+c; }

/* ------------------------------------------------ */
/* macro chaos                                      */
/* ------------------------------------------------ */

#define MAKE_MATH(name) \
float math_##name(float a,float b,float c){return a+b+c;}

MAKE_MATH(macro_a)
MAKE_MATH(macro_b)
MAKE_MATH(macro_c)

/* nested macro */

#define MRET float
#define MPARAM float

MRET math_macro_nested(MPARAM a,MPARAM b,MPARAM c){ return a+b+c; }

/* ------------------------------------------------ */
/* declaration traps                                */
/* ------------------------------------------------ */

/* pointer trap */

float trap_ptr(float *a,float b,float c){ return *a+b+c; }

/* array decay trap */

float trap_array(float a,float b,float c[3]){ return a+b+c[0]; }

/* typedef array trap */

float trap_typedef_array(arr3 a,float b,float c){ return a[0]+b+c; }

/* struct trap */

float trap_struct(V3 v,float b,float c){ return v.x+b+c; }

/* function pointer trap */

float trap_fn(FN3 fn,float a,float b){ return fn(a,b,0); }

/* wrong return */

double trap_return(float a,float b,float c){ return a+b+c; }

/* wrong arity */

float trap_two(float a,float b){ return a+b; }

float trap_four(float a,float b,float c,float d){ return a+b+c+d; }

/* ------------------------------------------------ */
/* redeclaration chaos                              */
/* ------------------------------------------------ */

float math_redeclare(float,float,float);
extern float math_redeclare(float,float,float);
float math_redeclare(float a,float b,float c){ return a+b+c; }

/* ------------------------------------------------ */
/* function pointer declarations                    */
/* ------------------------------------------------ */

float (*ptr_math)(float,float,float)=math_basic;

float (*table[])(float,float,float)=
{
    math_basic,
    math_typedef,
    math_struct_use
};

/* ------------------------------------------------ */
/* shadowing                                        */
/* ------------------------------------------------ */

float noise_shadow(float x)
{
    float math_fake = 0;
    return math_fake + x;
}

/* ------------------------------------------------ */
/* nested scopes                                    */
/* ------------------------------------------------ */

float wrapper(float a,float b,float c)
{
    {
        float a2=a;
        float b2=b;
        float c2=c;
        a2+=b2+c2;
    }
    return math_basic(a,b,c);
}

/* ------------------------------------------------ */
/* K&R style declaration                            */
/* ------------------------------------------------ */

float math_knr(a,b,c)
float a;
float b;
float c;
{
    return a+b+c;
}

/* ------------------------------------------------ */
/* conditional compilation                          */
/* ------------------------------------------------ */

#if 1
float math_ifdef(float a,float b,float c){ return a+b+c; }
#endif

/* ------------------------------------------------ */
/* main                                             */
/* ------------------------------------------------ */

int main()
{
    float r=0;

    r+=math_basic(1,2,3);
    r+=math_typedef(1,2,3);
    r+=math_struct_use(1,2,3);

    printf("%f\n",r);

    return 0;
}
