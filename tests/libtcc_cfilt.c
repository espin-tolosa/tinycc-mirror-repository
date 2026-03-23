#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <libtcc.h>

static int contains(const char *name, char **list)
{
    for (int i = 0; list[i] != NULL; ++i)
    {
        if (strcmp(name, list[i]) == 0)
            return 1;
    }
    return 0;
}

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
        fprintf( stderr, "[TCC] failed: tcc_add_include_path (%s)\n", input );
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
        "match_const",
        "match_mixed",
        "match_typedef_chain",
        "match_nested_typedef",
        "match_static",
        "match_inline",
        "match_paren",
        "match_proto",
        "match_array_decay",
        "match_array_typedef",
        "match_void_typedef",
        "match_ifdef",
        "match_macro1",
        "match_macro2",
        "match_macro_types",
        "match_const_mismatch",
        "match_reorder", /* keep/remove depending on policy */
        NULL,
    };

    printf("Discovered functions:\n");

    for (int i = 0; func_list[i] != NULL; ++i)
    {
        printf("  %s\n", func_list[i]);
    }

    int nb_expected = sizeof(expected)/sizeof(expected[0]) - 1;

    /* --- check all expected are present --- */
    for (int i = 0; i < nb_expected; ++i)
    {
        if (!contains(expected[i], func_list))
        {
            printf("cfilt failed: missing expected symbol %s\n", expected[i]);

            printf("Found symbols:\n");
            for (int j = 0; func_list[j]; ++j)
                printf("  %s\n", func_list[j]);

            assert(0);
        }
    }

    /* --- check no unexpected symbols --- */
    for (int j = 0; func_list[j] != NULL; ++j)
    {
        if (!contains(func_list[j], (char **)expected))
        {
            printf("cfilt failed: unexpected symbol %s\n", func_list[j]);

            printf("Expected symbols:\n");
            for (int i = 0; expected[i]; ++i)
                printf("  %s\n", expected[i]);

            assert(0);
        }
    }

    tcc_delete( s );

    printf(" tcc -cfilt (pointer API) OK\n");

    return 0;
}

int main( int argc, char **argv )
{
    assert( argc == 2 );

    const char * input  = argv[1];

    test_cfilt(input);

    return 0;
}
