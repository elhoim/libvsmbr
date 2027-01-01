/*
 * Tools vsmbrinfo functions test program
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vsmbr_test_function_hooks.h"
#include "vsmbr_test_functions.h"
#include "vsmbr_test_libcerror.h"
#include "vsmbr_test_libvsmbr.h"
#include "vsmbr_test_macros.h"
#include "vsmbr_test_memory.h"
#include "vsmbr_test_rwlock.h"
#include "vsmbr_test_unused.h"

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#include "../vsmbrtools/info_handle.h"
#include "../vsmbrtools/vsmbrtools_getopt.h"
#include "../vsmbrtools/vsmbrtools_signal.h"

#if defined( __GNUC__ ) && !defined( LIBVSMBR_DLL_IMPORT )
#include "../libvsmbr/libvsmbr_volume.h"
#endif

/* The build renames the main function of vsmbrinfo.c to vsmbrinfo_main
 * undo the renaming for the main function of this test program
 */
#undef main
#undef wmain

extern info_handle_t *vsmbrinfo_info_handle;
extern int vsmbrinfo_abort;

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int vsmbrinfo_main(
     int argc,
     wchar_t * const argv[] );
#else
int vsmbrinfo_main(
     int argc,
     char * const argv[] );
#endif

void vsmbrinfo_signal_handler(
      vsmbrtools_signal_t signal );

#if defined( HAVE_UNISTD_H )

/* The captured output of stdout and stderr
 */
static char vsmbr_test_tools_vsmbrinfo_output[ 16384 ];

static FILE *vsmbr_test_tools_vsmbrinfo_capture_stream = NULL;
static int vsmbr_test_tools_vsmbrinfo_stdout           = -1;
static int vsmbr_test_tools_vsmbrinfo_stderr           = -1;

/* Restores stdout and stderr and closes the temporary file
 */
static void vsmbr_test_tools_vsmbrinfo_capture_restore(
             void )
{
	if( vsmbr_test_tools_vsmbrinfo_stdout != -1 )
	{
		dup2(
		 vsmbr_test_tools_vsmbrinfo_stdout,
		 1 );

		close(
		 vsmbr_test_tools_vsmbrinfo_stdout );

		vsmbr_test_tools_vsmbrinfo_stdout = -1;
	}
	if( vsmbr_test_tools_vsmbrinfo_stderr != -1 )
	{
		dup2(
		 vsmbr_test_tools_vsmbrinfo_stderr,
		 2 );

		close(
		 vsmbr_test_tools_vsmbrinfo_stderr );

		vsmbr_test_tools_vsmbrinfo_stderr = -1;
	}
	if( vsmbr_test_tools_vsmbrinfo_capture_stream != NULL )
	{
		fclose(
		 vsmbr_test_tools_vsmbrinfo_capture_stream );

		vsmbr_test_tools_vsmbrinfo_capture_stream = NULL;
	}
}

/* Redirects stdout and stderr to a temporary file
 * Returns 1 if successful or -1 on error
 */
static int vsmbr_test_tools_vsmbrinfo_capture_start(
            void )
{
	int capture_descriptor = -1;

	fflush(
	 stdout );

	fflush(
	 stderr );

	vsmbr_test_tools_vsmbrinfo_capture_stream = tmpfile();

	if( vsmbr_test_tools_vsmbrinfo_capture_stream == NULL )
	{
		return( -1 );
	}
	capture_descriptor = fileno(
	                      vsmbr_test_tools_vsmbrinfo_capture_stream );

	vsmbr_test_tools_vsmbrinfo_stdout = dup(
	                                     1 );

	vsmbr_test_tools_vsmbrinfo_stderr = dup(
	                                     2 );

	if( ( vsmbr_test_tools_vsmbrinfo_stdout == -1 )
	 || ( vsmbr_test_tools_vsmbrinfo_stderr == -1 )
	 || ( dup2(
	       capture_descriptor,
	       1 ) == -1 )
	 || ( dup2(
	       capture_descriptor,
	       2 ) == -1 ) )
	{
		vsmbr_test_tools_vsmbrinfo_capture_restore();

		return( -1 );
	}
	return( 1 );
}

/* Reads the captured output and restores stdout and stderr
 */
static void vsmbr_test_tools_vsmbrinfo_capture_stop(
             void )
{
	size_t read_count = 0;

	fflush(
	 stdout );

	fflush(
	 stderr );

	rewind(
	 vsmbr_test_tools_vsmbrinfo_capture_stream );

	read_count = file_stream_read(
	              vsmbr_test_tools_vsmbrinfo_capture_stream,
	              vsmbr_test_tools_vsmbrinfo_output,
	              sizeof( vsmbr_test_tools_vsmbrinfo_output ) - 1 );

	vsmbr_test_tools_vsmbrinfo_output[ read_count ] = 0;

	vsmbr_test_tools_vsmbrinfo_capture_restore();
}

/* Determines if the captured output contains a string
 * Returns 1 if it does or 0 if not
 */
static int vsmbr_test_tools_vsmbrinfo_output_contains(
            const char *string )
{
	if( narrow_string_search_string(
	     vsmbr_test_tools_vsmbrinfo_output,
	     string,
	     narrow_string_length(
	      vsmbr_test_tools_vsmbrinfo_output ) ) != NULL )
	{
		return( 1 );
	}
	return( 0 );
}

/* Runs the vsmbrinfo main function and captures its output
 * Returns the exit status of vsmbrinfo or -1 on error
 */
static int vsmbr_test_tools_vsmbrinfo_run(
            int number_of_arguments,
            system_character_t *arguments[] )
{
	int result                      = 0;

#if defined( HAVE_VSMBR_TEST_MEMORY )
	int malloc_attempts_before_fail = vsmbr_test_malloc_attempts_before_fail;

	/* The capture of the output must not be affected by a failing malloc
	 */
	vsmbr_test_malloc_attempts_before_fail = -1;
#endif
	if( vsmbr_test_tools_vsmbrinfo_capture_start() != 1 )
	{
		return( -1 );
	}
	/* Restart the option parsing
	 */
	optind = 1;

#if defined( HAVE_VSMBR_TEST_MEMORY )
	vsmbr_test_malloc_attempts_before_fail = malloc_attempts_before_fail;
#endif
	result = vsmbrinfo_main(
	          number_of_arguments,
	          arguments );

#if defined( HAVE_VSMBR_TEST_MEMORY )
	malloc_attempts_before_fail            = vsmbr_test_malloc_attempts_before_fail;
	vsmbr_test_malloc_attempts_before_fail = -1;
#endif
	vsmbr_test_tools_vsmbrinfo_capture_stop();

#if defined( HAVE_VSMBR_TEST_MEMORY )
	vsmbr_test_malloc_attempts_before_fail = malloc_attempts_before_fail;
#endif
	return( result );
}

/* Checks the exit status and the captured output of a vsmbrinfo run
 * Returns 1 if successful or 0 if not
 */
static int vsmbr_test_tools_vsmbrinfo_check_run(
            int exit_status,
            int expected_exit_status,
            const char *expected_output )
{
	int result = 0;

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "exit_status",
	 exit_status,
	 expected_exit_status );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "vsmbrinfo_info_handle",
	 vsmbrinfo_info_handle );

	result = vsmbr_test_tools_vsmbrinfo_output_contains(
	          expected_output );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( vsmbrinfo_info_handle != NULL )
	{
		info_handle_free(
		 &vsmbrinfo_info_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_UNISTD_H ) */

#if defined( HAVE_VSMBR_TEST_FUNCTION_HOOKS ) && defined( HAVE_UNISTD_H )

/* Tests the vsmbrinfo main function with output initialization failing
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_tools_vsmbrinfo_initialize_errors(
     void )
{
	system_character_t *arguments[ 2 ];

	int exit_status = 0;
	int result      = 0;

	arguments[ 0 ] = (system_character_t *) _SYSTEM_STRING( "vsmbrinfo" );
	arguments[ 1 ] = (system_character_t *) _SYSTEM_STRING( "tmp_vsmbr_test_tools_vsmbrinfo.raw" );

	/* Test with setvbuf failing in vsmbrtools_output_initialize
	 */
	vsmbr_test_setvbuf_attempts_before_fail = 0;

	exit_status = vsmbr_test_tools_vsmbrinfo_run(
	               2,
	               arguments );

	if( vsmbr_test_setvbuf_attempts_before_fail != -1 )
	{
		vsmbr_test_setvbuf_attempts_before_fail = -1;

		result = vsmbr_test_tools_vsmbrinfo_check_run(
		          exit_status,
		          EXIT_SUCCESS,
		          "Number of partitions\t: 3" );
	}
	else
	{
		result = vsmbr_test_tools_vsmbrinfo_check_run(
		          exit_status,
		          EXIT_FAILURE,
		          "Unable to initialize output settings." );
	}
	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( HAVE_VSMBR_TEST_FUNCTION_HOOKS ) && defined( HAVE_UNISTD_H ) */

#if defined( HAVE_UNISTD_H )

/* Tests the vsmbrinfo main function
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_tools_vsmbrinfo_main(
     void )
{
	system_character_t *arguments[ 5 ];

	int exit_status = 0;
	int result      = 0;

	arguments[ 0 ] = (system_character_t *) _SYSTEM_STRING( "vsmbrinfo" );

	/* Test options that do not need a source
	 */
	arguments[ 1 ] = (system_character_t *) _SYSTEM_STRING( "-h" );

	exit_status = vsmbr_test_tools_vsmbrinfo_run(
	               2,
	               arguments );

	result = vsmbr_test_tools_vsmbrinfo_check_run(
	          exit_status,
	          EXIT_SUCCESS,
	          "Use vsmbrinfo to determine information" );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	arguments[ 1 ] = (system_character_t *) _SYSTEM_STRING( "-V" );

	exit_status = vsmbr_test_tools_vsmbrinfo_run(
	               2,
	               arguments );

	result = vsmbr_test_tools_vsmbrinfo_check_run(
	          exit_status,
	          EXIT_SUCCESS,
	          "Copyright" );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	arguments[ 1 ] = (system_character_t *) _SYSTEM_STRING( "-Z" );

	exit_status = vsmbr_test_tools_vsmbrinfo_run(
	               2,
	               arguments );

	result = vsmbr_test_tools_vsmbrinfo_check_run(
	          exit_status,
	          EXIT_FAILURE,
	          "Invalid argument: -Z" );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	exit_status = vsmbr_test_tools_vsmbrinfo_run(
	               1,
	               arguments );

	result = vsmbr_test_tools_vsmbrinfo_check_run(
	          exit_status,
	          EXIT_FAILURE,
	          "Missing source image." );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	arguments[ 1 ] = (system_character_t *) _SYSTEM_STRING( "-b" );
	arguments[ 2 ] = (system_character_t *) _SYSTEM_STRING( "100" );
	arguments[ 3 ] = (system_character_t *) _SYSTEM_STRING( "tmp_vsmbr_test_tools_vsmbrinfo.raw" );

	exit_status = vsmbr_test_tools_vsmbrinfo_run(
	               4,
	               arguments );

	result = vsmbr_test_tools_vsmbrinfo_check_run(
	          exit_status,
	          EXIT_FAILURE,
	          "Unable to set bytes per sector." );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	arguments[ 1 ] = (system_character_t *) _SYSTEM_STRING( "vsmbr_test_tools_vsmbrinfo_nonexistent" );

	exit_status = vsmbr_test_tools_vsmbrinfo_run(
	               2,
	               arguments );

	result = vsmbr_test_tools_vsmbrinfo_check_run(
	          exit_status,
	          EXIT_FAILURE,
	          "Unable to open: vsmbr_test_tools_vsmbrinfo_nonexistent." );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	arguments[ 1 ] = (system_character_t *) _SYSTEM_STRING( "-b" );
	arguments[ 2 ] = (system_character_t *) _SYSTEM_STRING( "4096" );
	arguments[ 3 ] = (system_character_t *) _SYSTEM_STRING( "-v" );
	arguments[ 4 ] = (system_character_t *) _SYSTEM_STRING( "tmp_vsmbr_test_tools_vsmbrinfo.raw" );

	exit_status = vsmbr_test_tools_vsmbrinfo_run(
	               5,
	               arguments );

	result = vsmbr_test_tools_vsmbrinfo_check_run(
	          exit_status,
	          EXIT_FAILURE,
	          "Unable to open: tmp_vsmbr_test_tools_vsmbrinfo.raw." );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	arguments[ 1 ] = (system_character_t *) _SYSTEM_STRING( "tmp_vsmbr_test_tools_vsmbrinfo.raw" );

	exit_status = vsmbr_test_tools_vsmbrinfo_run(
	               2,
	               arguments );

	result = vsmbr_test_tools_vsmbrinfo_check_run(
	          exit_status,
	          EXIT_SUCCESS,
	          "Disk identity\t\t: 0x11223344" );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vsmbr_test_tools_vsmbrinfo_output_contains(
	          "Number of partitions\t: 3" );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	arguments[ 1 ] = (system_character_t *) _SYSTEM_STRING( "-b" );
	arguments[ 2 ] = (system_character_t *) _SYSTEM_STRING( "512" );
	arguments[ 3 ] = (system_character_t *) _SYSTEM_STRING( "tmp_vsmbr_test_tools_vsmbrinfo.raw" );

	exit_status = vsmbr_test_tools_vsmbrinfo_run(
	               4,
	               arguments );

	result = vsmbr_test_tools_vsmbrinfo_check_run(
	          exit_status,
	          EXIT_SUCCESS,
	          "Bytes per sector\t: 512" );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	arguments[ 1 ] = (system_character_t *) _SYSTEM_STRING( "-v" );
	arguments[ 2 ] = (system_character_t *) _SYSTEM_STRING( "tmp_vsmbr_test_tools_vsmbrinfo.raw" );

	exit_status = vsmbr_test_tools_vsmbrinfo_run(
	               3,
	               arguments );

	result = vsmbr_test_tools_vsmbrinfo_check_run(
	          exit_status,
	          EXIT_SUCCESS,
	          "Number of partitions\t: 3" );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( HAVE_UNISTD_H ) */

#if defined( HAVE_VSMBR_TEST_MEMORY ) && defined( HAVE_UNISTD_H )

/* Tests the vsmbrinfo main function with malloc failing
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_tools_vsmbrinfo_main_memory_errors(
     void )
{
	system_character_t *arguments[ 2 ];

	int result      = 0;
	int test_number = 0;

	arguments[ 0 ] = (system_character_t *) _SYSTEM_STRING( "vsmbrinfo" );
	arguments[ 1 ] = (system_character_t *) _SYSTEM_STRING( "tmp_vsmbr_test_tools_vsmbrinfo.raw" );

	/* Test with malloc failing
	 */
	for( test_number = 0;
	     test_number < 128;
	     test_number++ )
	{
		vsmbr_test_malloc_attempts_before_fail = test_number;

		result = vsmbr_test_tools_vsmbrinfo_run(
		          2,
		          arguments );

		if( vsmbr_test_malloc_attempts_before_fail != -1 )
		{
			vsmbr_test_malloc_attempts_before_fail = -1;

			break;
		}
		VSMBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_FAILURE );

		VSMBR_TEST_ASSERT_IS_NULL(
		 "vsmbrinfo_info_handle",
		 vsmbrinfo_info_handle );
	}
	/* The program succeeds when no memory function fails
	 */
	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	return( 1 );

on_error:
	if( vsmbrinfo_info_handle != NULL )
	{
		info_handle_free(
		 &vsmbrinfo_info_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_VSMBR_TEST_MEMORY ) && defined( HAVE_UNISTD_H ) */

#if defined( HAVE_VSMBR_TEST_RWLOCK_HOOK ) && defined( HAVE_UNISTD_H )

/* Tests the vsmbrinfo main function with read/write lock functions failing
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_tools_vsmbrinfo_main_rwlock_errors(
     void )
{
	system_character_t *arguments[ 2 ];

	int exit_status = 0;
	int result      = 0;

	arguments[ 0 ] = (system_character_t *) _SYSTEM_STRING( "vsmbrinfo" );
	arguments[ 1 ] = (system_character_t *) _SYSTEM_STRING( "tmp_vsmbr_test_tools_vsmbrinfo.raw" );

	/* Test with pthread_rwlock_rdlock failing in info_handle_partitions_fprint
	 */
	vsmbr_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	exit_status = vsmbr_test_tools_vsmbrinfo_run(
	               2,
	               arguments );

	if( vsmbr_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		vsmbr_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

		result = vsmbr_test_tools_vsmbrinfo_check_run(
		          exit_status,
		          EXIT_SUCCESS,
		          "Number of partitions\t: 3" );
	}
	else
	{
		result = vsmbr_test_tools_vsmbrinfo_check_run(
		          exit_status,
		          EXIT_FAILURE,
		          "Unable to print partitions information." );
	}
	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with the 4th pthread_rwlock_wrlock failing, in info_handle_close_input
	 */
	vsmbr_test_pthread_rwlock_wrlock_attempts_before_fail = 3;

	exit_status = vsmbr_test_tools_vsmbrinfo_run(
	               2,
	               arguments );

	if( vsmbr_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		vsmbr_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

		result = vsmbr_test_tools_vsmbrinfo_check_run(
		          exit_status,
		          EXIT_SUCCESS,
		          "Number of partitions\t: 3" );
	}
	else
	{
		result = vsmbr_test_tools_vsmbrinfo_check_run(
		          exit_status,
		          EXIT_FAILURE,
		          "Unable to close info handle." );
	}
	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with pthread_rwlock_destroy failing in info_handle_free, after
	 * the 3 partitions were freed
	 */
	vsmbr_test_pthread_rwlock_destroy_attempts_before_fail = 3;

	exit_status = vsmbr_test_tools_vsmbrinfo_run(
	               2,
	               arguments );

	if( vsmbr_test_pthread_rwlock_destroy_attempts_before_fail != -1 )
	{
		vsmbr_test_pthread_rwlock_destroy_attempts_before_fail = -1;

		result = vsmbr_test_tools_vsmbrinfo_check_run(
		          exit_status,
		          EXIT_SUCCESS,
		          "Number of partitions\t: 3" );
	}
	else
	{
		result = vsmbr_test_tools_vsmbrinfo_check_run(
		          exit_status,
		          EXIT_FAILURE,
		          "Unable to free info handle." );
	}
	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( HAVE_VSMBR_TEST_RWLOCK_HOOK ) && defined( HAVE_UNISTD_H ) */

/* Tests the vsmbrinfo_signal_handler function
 * This test needs to run last since the signal handler closes stdin
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_tools_vsmbrinfo_signal_handler(
     void )
{
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_UNISTD_H ) && defined( __GNUC__ ) && !defined( LIBVSMBR_DLL_IMPORT )
	libvsmbr_io_handle_t *io_handle = NULL;
#endif

	/* Test the signal handler with an info handle
	 */
	result = info_handle_initialize(
	          &vsmbrinfo_info_handle,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	vsmbrinfo_abort = 0;

	vsmbrinfo_signal_handler(
	 (vsmbrtools_signal_t) 0 );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "vsmbrinfo_abort",
	 vsmbrinfo_abort,
	 1 );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "vsmbrinfo_info_handle->abort",
	 vsmbrinfo_info_handle->abort,
	 1 );

#if defined( HAVE_UNISTD_H ) && defined( __GNUC__ ) && !defined( LIBVSMBR_DLL_IMPORT )

	/* Test the signal handler with info_handle_signal_abort failing
	 * and with stdin already closed
	 *
	 * The previous call closed file descriptor 0, occupy it so that the capture does not use it
	 */
	result = dup(
	          1 );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = vsmbr_test_tools_vsmbrinfo_capture_start();

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle = ( (libvsmbr_internal_volume_t *) vsmbrinfo_info_handle->input_volume )->io_handle;

	( (libvsmbr_internal_volume_t *) vsmbrinfo_info_handle->input_volume )->io_handle = NULL;

	close(
	 0 );

	vsmbrinfo_signal_handler(
	 (vsmbrtools_signal_t) 0 );

	vsmbr_test_tools_vsmbrinfo_capture_stop();

	( (libvsmbr_internal_volume_t *) vsmbrinfo_info_handle->input_volume )->io_handle = io_handle;

	result = vsmbr_test_tools_vsmbrinfo_output_contains(
	          "unable to signal info handle to abort." );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vsmbr_test_tools_vsmbrinfo_output_contains(
	          "unable to close stdin." );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( HAVE_UNISTD_H ) && defined( __GNUC__ ) && !defined( LIBVSMBR_DLL_IMPORT ) */

	result = info_handle_free(
	          &vsmbrinfo_info_handle,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( vsmbrinfo_info_handle != NULL )
	{
		info_handle_free(
		 &vsmbrinfo_info_handle,
		 NULL );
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
	libcerror_error_t *error = NULL;
	int result               = 0;

	VSMBR_TEST_UNREFERENCED_PARAMETER( argc )
	VSMBR_TEST_UNREFERENCED_PARAMETER( argv )

	result = vsmbr_test_create_synthetic_mbr_file(
	          _SYSTEM_STRING( "tmp_vsmbr_test_tools_vsmbrinfo.raw" ),
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_VSMBR_TEST_FUNCTION_HOOKS ) && defined( HAVE_UNISTD_H )

	VSMBR_TEST_RUN(
	 "vsmbrinfo_initialize_errors",
	 vsmbr_test_tools_vsmbrinfo_initialize_errors );

#endif /* defined( HAVE_VSMBR_TEST_FUNCTION_HOOKS ) && defined( HAVE_UNISTD_H ) */

#if defined( HAVE_UNISTD_H )

	VSMBR_TEST_RUN(
	 "vsmbrinfo_main",
	 vsmbr_test_tools_vsmbrinfo_main );

#endif /* defined( HAVE_UNISTD_H ) */

#if defined( HAVE_VSMBR_TEST_MEMORY ) && defined( HAVE_UNISTD_H )

	VSMBR_TEST_RUN(
	 "vsmbrinfo_main_memory_errors",
	 vsmbr_test_tools_vsmbrinfo_main_memory_errors );

#endif /* defined( HAVE_VSMBR_TEST_MEMORY ) && defined( HAVE_UNISTD_H ) */

#if defined( HAVE_VSMBR_TEST_RWLOCK_HOOK ) && defined( HAVE_UNISTD_H )

	VSMBR_TEST_RUN(
	 "vsmbrinfo_main_rwlock_errors",
	 vsmbr_test_tools_vsmbrinfo_main_rwlock_errors );

#endif /* defined( HAVE_VSMBR_TEST_RWLOCK_HOOK ) && defined( HAVE_UNISTD_H ) */

	VSMBR_TEST_RUN(
	 "vsmbrinfo_signal_handler",
	 vsmbr_test_tools_vsmbrinfo_signal_handler );

	vsmbr_test_remove_file(
	 _SYSTEM_STRING( "tmp_vsmbr_test_tools_vsmbrinfo.raw" ) );

	return( EXIT_SUCCESS );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	vsmbr_test_remove_file(
	 _SYSTEM_STRING( "tmp_vsmbr_test_tools_vsmbrinfo.raw" ) );

	return( EXIT_FAILURE );
}

