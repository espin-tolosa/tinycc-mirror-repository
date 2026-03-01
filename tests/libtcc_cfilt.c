#include <stdio.h>
#include <assert.h>
#include <libtcc.h>

static int list_cfilt( const char * input, const char * output )
{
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

    if ( tcc_add_file( s, input ) != 0 )
    {
        fprintf( stderr, "[TCC] failed: tcc_add_file (%s)\n", input );
        return 1;
    }

    if ( tcc_output_file( s, output ) != 0 )
    {
        fprintf( stderr, "[TCC] failed: tcc_output_file (%s)\n", output );
        return 1;
    }

    const char ** func_list = tcc_cfilt( s );

    while(*func_list)
    {
        printf("- %s\n", *func_list++ );
    }

    tcc_delete( s );

    return 0;
}

int main( int argc, char **argv )
{
    assert( argc == 3 );

    const char * input  = argv[1];
    const char * output = argv[2];

    list_cfilt(input, output);

    return 0;
}
