/*
 * Tools getopt functions test program
 *
 * Copyright (C) 2010-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vsmbr_test_macros.h"
#include "vsmbr_test_unused.h"

#include "../vsmbrtools/vsmbrtools_getopt.h"

/* Test options containing an option with an argument, an option without an argument,
 * an option without help text and a positional argument
 */
vsmbrtools_option_t vsmbr_test_tools_getopt_options1[] = {
	{ 'a', "alpha", "The alpha option" },
	{ 'b', NULL, "The beta option" },
	{ 'c', "charlie", NULL },
	{ 0, NULL, "The positional argument" } };

vsmbrtools_option_t vsmbr_test_tools_getopt_options2[] = {
	{ 'a', "alpha_long_option_name", "The alpha option with a very long help description that wraps over multiple lines in usage output" },
	{ 'd', "delta_long_option_name", "The delta option" },
	{ 'e', "echo_long_option_name", "The echo option" },
	{ 'f', "foxtrot_long_option_name", "The foxtrot option" },
	{ 'g', "golf_long_option_name", "The golf option" },
	{ 'h', NULL, "Shows this help" },
	{ 'v', NULL, "Verbose output" },
	{ 'V', NULL, "Print version" },
	{ 0, "source", "The source file to process" } };

/* Tests the vsmbrtools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_tools_getopt_wrapped_fprint(
     void )
{
	const char *long_text  = "The text that is wrapped over multiple lines using a small maximum line length.";
	const char *short_text = "The text that is wrapped over multiple lines.";
	const char *start_text = "The text that is wrapped over multiple lines using a start line index.";
	FILE *stream           = NULL;
	size_t text_length     = 0;

	/* Test invocation of function only
	 */
	stream = tmpfile();

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	text_length = narrow_string_length(
	               short_text );

	vsmbrtools_getopt_wrapped_fprint(
	 NULL,
	 80,
	 0,
	 "",
	 short_text,
	 text_length );

	vsmbrtools_getopt_wrapped_fprint(
	 stream,
	 0,
	 0,
	 "",
	 short_text,
	 text_length );

	vsmbrtools_getopt_wrapped_fprint(
	 stream,
	 80,
	 -1,
	 "",
	 short_text,
	 text_length );

	vsmbrtools_getopt_wrapped_fprint(
	 stream,
	 80,
	 80,
	 "",
	 short_text,
	 text_length );

	vsmbrtools_getopt_wrapped_fprint(
	 stream,
	 80,
	 0,
	 "",
	 NULL,
	 0 );

	vsmbrtools_getopt_wrapped_fprint(
	 stream,
	 80,
	 0,
	 NULL,
	 short_text,
	 text_length );

	vsmbrtools_getopt_wrapped_fprint(
	 stream,
	 80,
	 0,
	 "",
	 short_text,
	 text_length );

	text_length = narrow_string_length(
	               long_text );

	vsmbrtools_getopt_wrapped_fprint(
	 stream,
	 20,
	 0,
	 "  ",
	 long_text,
	 text_length );

	text_length = narrow_string_length(
	               start_text );

	vsmbrtools_getopt_wrapped_fprint(
	 stream,
	 40,
	 4,
	 "  ",
	 start_text,
	 text_length );

	fclose(
	 stream );

	stream = NULL;

	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 0 );
}

/* Tests the vsmbrtools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_tools_getopt_usage_fprint(
     void )
{
	FILE *stream          = NULL;
	int number_of_options = 0;

	/* Test invocation of function only
	 */
	stream = tmpfile();

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	number_of_options = (int) ( sizeof( vsmbr_test_tools_getopt_options1 ) / sizeof( vsmbrtools_option_t ) );

	vsmbrtools_getopt_usage_fprint(
	 NULL,
	 "vsmbrtest",
	 "The description of the test program.",
	 vsmbr_test_tools_getopt_options1,
	 number_of_options );

	vsmbrtools_getopt_usage_fprint(
	 stream,
	 NULL,
	 "The description of the test program.",
	 vsmbr_test_tools_getopt_options1,
	 number_of_options );

	vsmbrtools_getopt_usage_fprint(
	 stream,
	 "vsmbrtest",
	 "The description of the test program.",
	 NULL,
	 0 );

	vsmbrtools_getopt_usage_fprint(
	 stream,
	 "vsmbrtest",
	 NULL,
	 vsmbr_test_tools_getopt_options1,
	 number_of_options );

	vsmbrtools_getopt_usage_fprint(
	 stream,
	 "vsmbrtest",
	 "The description of the test program.",
	 vsmbr_test_tools_getopt_options1,
	 number_of_options );

	vsmbrtools_getopt_usage_fprint(
	 stream,
	 "vsmbrtest",
	 "The description of the test program.",
	 vsmbr_test_tools_getopt_options1,
	 0 );

	number_of_options = (int) ( sizeof( vsmbr_test_tools_getopt_options2 ) / sizeof( vsmbrtools_option_t ) );

	vsmbrtools_getopt_usage_fprint(
	 stream,
	 "vsmbrtest",
	 "The description of the test program.",
	 vsmbr_test_tools_getopt_options2,
	 number_of_options );

	fclose(
	 stream );

	stream = NULL;

	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 0 );
}

/* Tests the vsmbrtools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_tools_getopt_get_options_string(
     void )
{
	const system_character_t expected_options_string[] = { 'a', ':', 'b', 0 };
	system_character_t options_string[ 16 ]            = { 0 };
	size_t options_string_size                         = 0;
	int number_of_options                              = 0;
	int result                                         = 0;

	number_of_options   = (int) ( sizeof( vsmbr_test_tools_getopt_options1 ) / sizeof( vsmbrtools_option_t ) );
	options_string_size = sizeof( options_string ) / sizeof( system_character_t );

	/* Test error cases
	 */
	result = vsmbrtools_getopt_get_options_string(
	          NULL,
	          0,
	          options_string,
	          options_string_size );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = vsmbrtools_getopt_get_options_string(
	          vsmbr_test_tools_getopt_options1,
	          number_of_options,
	          NULL,
	          0 );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = vsmbrtools_getopt_get_options_string(
	          vsmbr_test_tools_getopt_options1,
	          number_of_options,
	          options_string,
	          0 );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = vsmbrtools_getopt_get_options_string(
	          vsmbr_test_tools_getopt_options1,
	          number_of_options,
	          options_string,
	          1 );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = vsmbrtools_getopt_get_options_string(
	          vsmbr_test_tools_getopt_options1,
	          number_of_options,
	          options_string,
	          2 );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = vsmbrtools_getopt_get_options_string(
	          vsmbr_test_tools_getopt_options1,
	          number_of_options,
	          options_string,
	          3 );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	/* Test regular cases
	 */
	result = vsmbrtools_getopt_get_options_string(
	          vsmbr_test_tools_getopt_options1,
	          number_of_options,
	          options_string,
	          options_string_size );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          options_string,
	          expected_options_string,
	          sizeof( expected_options_string ) );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = vsmbrtools_getopt_get_options_string(
	          vsmbr_test_tools_getopt_options1,
	          0,
	          options_string,
	          options_string_size );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the vsmbrtools_getopt_usage_fprint function with a positional argument
 * that does not fit on the usage line
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_tools_getopt_usage_fprint_long_argument(
     void )
{
	vsmbrtools_option_t options[] = {
		{ 'a', NULL, "The alpha option" },
		{ 0, "a_positional_argument_with_a_name_that_is_longer_than_a_line_of_the_usage_information_text", "The argument" } };

	char output[ 1024 ];

	FILE *stream        = NULL;
	const char *pointer = NULL;
	size_t read_count   = 0;
	int result          = 0;

	stream = tmpfile();

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	vsmbrtools_getopt_usage_fprint(
	 stream,
	 "vsmbrtest",
	 "The description of the test program.",
	 options,
	 2 );

	rewind(
	 stream );

	read_count = file_stream_read(
	              stream,
	              output,
	              sizeof( output ) - 1 );

	output[ read_count ] = 0;

	/* The argument is printed on a new line
	 */
	pointer = narrow_string_search_character(
	           output,
	           '[',
	           read_count );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "pointer",
	 pointer );

	pointer = narrow_string_search_character(
	           pointer,
	           '\n',
	           narrow_string_length(
	            pointer ) );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "pointer",
	 pointer );

	pointer += 1;

	while( *pointer == ' ' )
	{
		pointer++;
	}
	result = narrow_string_compare(
	          pointer,
	          "a_positional_argument",
	          21 );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	fclose(
	 stream );

	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc VSMBR_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] VSMBR_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc VSMBR_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] VSMBR_TEST_ATTRIBUTE_UNUSED )
#endif
{
	VSMBR_TEST_UNREFERENCED_PARAMETER( argc )
	VSMBR_TEST_UNREFERENCED_PARAMETER( argv )

	VSMBR_TEST_RUN(
	 "vsmbrtools_getopt_wrapped_fprint",
	 vsmbr_test_tools_getopt_wrapped_fprint );

	VSMBR_TEST_RUN(
	 "vsmbrtools_getopt_usage_fprint",
	 vsmbr_test_tools_getopt_usage_fprint );

	VSMBR_TEST_RUN(
	 "vsmbrtools_getopt_usage_fprint_long_argument",
	 vsmbr_test_tools_getopt_usage_fprint_long_argument );

	VSMBR_TEST_RUN(
	 "vsmbrtools_getopt_get_options_string",
	 vsmbr_test_tools_getopt_get_options_string );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
