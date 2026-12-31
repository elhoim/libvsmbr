/*
 * Tools output functions test program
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
#include <types.h>

#include <stdio.h>

#if defined( HAVE_IO_H ) || defined( WINAPI )
#include <io.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vsmbr_test_function_hooks.h"
#include "vsmbr_test_libcerror.h"
#include "vsmbr_test_macros.h"
#include "vsmbr_test_unused.h"

#include "../vsmbrtools/vsmbrtools_output.h"

/* Tests the vsmbrtools_output_initialize function
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_tools_output_initialize(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

#if defined( HAVE_VSMBR_TEST_FUNCTION_HOOKS )
	int test_number          = 0;
#endif

	/* Test regular cases
	 */
	result = vsmbrtools_output_initialize(
	          _IONBF,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = vsmbrtools_output_initialize(
	          -1,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_VSMBR_TEST_FUNCTION_HOOKS )
	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		vsmbr_test_setvbuf_attempts_before_fail = test_number;

		result = vsmbrtools_output_initialize(
		          _IONBF,
		          &error );

		if( vsmbr_test_setvbuf_attempts_before_fail != -1 )
		{
			vsmbr_test_setvbuf_attempts_before_fail = -1;
		}
		else
		{
			VSMBR_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			VSMBR_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_VSMBR_TEST_FUNCTION_HOOKS ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the vsmbrtools_output_copyright_fprint function
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_tools_output_copyright_fprint(
     void )
{
	FILE *stream = NULL;

	/* Test the NULL stream case
	 */
	vsmbrtools_output_copyright_fprint(
	 NULL );

	/* Test with a temporary file stream
	 */
	stream = tmpfile();

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	vsmbrtools_output_copyright_fprint(
	 stream );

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

/* Tests the vsmbrtools_output_version_fprint function
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_tools_output_version_fprint(
     void )
{
	FILE *stream = NULL;

	/* Test the NULL stream and program cases
	 */
	vsmbrtools_output_version_fprint(
	 NULL,
	 NULL );

	/* Test with a temporary file stream
	 */
	stream = tmpfile();

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	vsmbrtools_output_version_fprint(
	 stream,
	 NULL );

	vsmbrtools_output_version_fprint(
	 stream,
	 "test" );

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

/* Tests the vsmbrtools_output_version_detailed_fprint function
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_tools_output_version_detailed_fprint(
     void )
{
	FILE *stream = NULL;

	/* Test the NULL stream and program cases
	 */
	vsmbrtools_output_version_detailed_fprint(
	 NULL,
	 NULL );

	/* Test with a temporary file stream
	 */
	stream = tmpfile();

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	vsmbrtools_output_version_detailed_fprint(
	 stream,
	 NULL );

	vsmbrtools_output_version_detailed_fprint(
	 stream,
	 "test" );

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
	 "vsmbrtools_output_initialize",
	 vsmbr_test_tools_output_initialize );

	VSMBR_TEST_RUN(
	 "vsmbrtools_output_copyright_fprint",
	 vsmbr_test_tools_output_copyright_fprint );

	VSMBR_TEST_RUN(
	 "vsmbrtools_output_version_fprint",
	 vsmbr_test_tools_output_version_fprint );

	VSMBR_TEST_RUN(
	 "vsmbrtools_output_version_detailed_fprint",
	 vsmbr_test_tools_output_version_detailed_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

