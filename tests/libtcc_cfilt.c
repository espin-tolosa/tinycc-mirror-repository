#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <libtcc.h>

static int test_cfilt(const char *input)
{
    char **func_list;

    TCCState * s = tcc_new();
    assert( s );

    if ( tcc_set_output_type( s, TCC_OUTPUT_OBJ ) != 0 )
    {
        fprintf( stderr, "[TCC] failed: tcc_set_output_type\n" );
        return 1;
    }

    if ( tcc_add_include_path( s, "../include" ) != 0 )
    {
        fprintf( stderr, "[TCC] failed: tcc_add_file (%s)\n", input );
        return 1;
    }

    if ( ( func_list = tcc_cfilt( s, input ) ) == NULL )
    {
        fprintf( stderr, "[TCC] failed: tcc_cfilt (%s)\n", input );
        return 1;
    }

    const char * expected[] =
    {
        "match_basic",
        "match_typedef",
        "match_chain",
        "match_const_return",
        "match_volatile_return",
        "match_static",
        "match_inline",
        "match_global",
        "match_struct_use",
        "match_proto",
        "match_paren",
        "match_typedef_params",
        "match_typedef_args",
        "match_typedef_return",
        "match_typedef_all",
        "match_const_typedef",
        "match_volatile_typedef",
        "match_nested_typedef",
        "match_global_use",
        "match_struct",
        "match_redeclare",
        "match_knr",
        "match_ifdef",
        "wrapper",
        "match_macro1",
        "match_macro2",
        "match_macro3",
        "match_macro_a",
        "match_macro_b",
        "match_macro_c",
        "match_macro_nested",
        "add",
        NULL,
    };

    int nb_expected = sizeof(expected)/sizeof(expected[0])-1;

    int i;
    for(i = 0; (i < nb_expected) && func_list[i] != NULL; ++i)
    {
        if ( strcmp(expected[i], func_list[i]) != 0 )
        {
            printf("cfilt failed: expected %s, given: %s\n", expected[i], func_list[i]);
            assert(0);
        }
    }

    assert(i==nb_expected);
    assert(func_list[nb_expected] == NULL);

    tcc_delete( s );

    printf(" tcc -cfilt OK\n");

    return 0;
}

int main( int argc, char **argv )
{
    assert( argc == 2 );

    const char * input  = argv[1];

    test_cfilt(input);

    return 0;
}
