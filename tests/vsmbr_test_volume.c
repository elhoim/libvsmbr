/*
 * Library volume type test program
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
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vsmbr_test_functions.h"
#include "vsmbr_test_getopt.h"
#include "vsmbr_test_libbfio.h"
#include "vsmbr_test_libcerror.h"
#include "vsmbr_test_libvsmbr.h"
#include "vsmbr_test_macros.h"
#include "vsmbr_test_memory.h"
#include "vsmbr_test_rwlock.h"
#include "vsmbr_test_unused.h"

#if defined( __GNUC__ ) && !defined( LIBVSMBR_DLL_IMPORT )
#include "../libvsmbr/libvsmbr_boot_record.h"
#include "../libvsmbr/libvsmbr_definitions.h"
#include "../libvsmbr/libvsmbr_volume.h"
#endif

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make vsmbr_test_volume generate verbose output
#define VSMBR_TEST_VOLUME_VERBOSE
 */

#if !defined( LIBVSMBR_HAVE_BFIO )

LIBVSMBR_EXTERN \
int libvsmbr_check_volume_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

LIBVSMBR_EXTERN \
int libvsmbr_volume_open_file_io_handle(
     libvsmbr_volume_t *volume,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libvsmbr_error_t **error );

#endif /* !defined( LIBVSMBR_HAVE_BFIO ) */

/* Creates and opens a source volume
 * Returns 1 if successful or -1 on error
 */
int vsmbr_test_volume_open_source(
     libvsmbr_volume_t **volume,
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error )
{
	static char *function = "vsmbr_test_volume_open_source";
	int result            = 0;

	if( volume == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid volume.",
		 function );

		return( -1 );
	}
	if( file_io_handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file IO handle.",
		 function );

		return( -1 );
	}
	if( libvsmbr_volume_initialize(
	     volume,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize volume.",
		 function );

		goto on_error;
	}
	result = libvsmbr_volume_open_file_io_handle(
	          *volume,
	          file_io_handle,
	          LIBVSMBR_OPEN_READ,
	          error );

	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open volume.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *volume != NULL )
	{
		libvsmbr_volume_free(
		 volume,
		 NULL );
	}
	return( -1 );
}

/* Closes and frees a source volume
 * Returns 1 if successful or -1 on error
 */
int vsmbr_test_volume_close_source(
     libvsmbr_volume_t **volume,
     libcerror_error_t **error )
{
	static char *function = "vsmbr_test_volume_close_source";
	int result            = 0;

	if( volume == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid volume.",
		 function );

		return( -1 );
	}
	if( libvsmbr_volume_close(
	     *volume,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close volume.",
		 function );

		result = -1;
	}
	if( libvsmbr_volume_free(
	     volume,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free volume.",
		 function );

		result = -1;
	}
	return( result );
}

/* Tests the libvsmbr_volume_initialize function
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_volume_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libvsmbr_volume_t *volume       = NULL;
	int result                      = 0;

#if defined( HAVE_VSMBR_TEST_MEMORY )
	int number_of_malloc_fail_tests = 5;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libvsmbr_volume_initialize(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_free(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvsmbr_volume_initialize(
	          NULL,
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

	volume = (libvsmbr_volume_t *) 0x12345678UL;

	result = libvsmbr_volume_initialize(
	          &volume,
	          &error );

	volume = NULL;

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_VSMBR_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libvsmbr_volume_initialize with malloc failing
		 */
		vsmbr_test_malloc_attempts_before_fail = test_number;

		result = libvsmbr_volume_initialize(
		          &volume,
		          &error );

		if( vsmbr_test_malloc_attempts_before_fail != -1 )
		{
			vsmbr_test_malloc_attempts_before_fail = -1;

			if( volume != NULL )
			{
				libvsmbr_volume_free(
				 &volume,
				 NULL );
			}
		}
		else
		{
			VSMBR_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			VSMBR_TEST_ASSERT_IS_NULL(
			 "volume",
			 volume );

			VSMBR_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libvsmbr_volume_initialize with memset failing
		 */
		vsmbr_test_memset_attempts_before_fail = test_number;

		result = libvsmbr_volume_initialize(
		          &volume,
		          &error );

		if( vsmbr_test_memset_attempts_before_fail != -1 )
		{
			vsmbr_test_memset_attempts_before_fail = -1;

			if( volume != NULL )
			{
				libvsmbr_volume_free(
				 &volume,
				 NULL );
			}
		}
		else
		{
			VSMBR_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			VSMBR_TEST_ASSERT_IS_NULL(
			 "volume",
			 volume );

			VSMBR_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_VSMBR_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libvsmbr_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvsmbr_volume_free function
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_volume_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvsmbr_volume_free(
	          NULL,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvsmbr_volume_open function
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_volume_open(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error  = NULL;
	libvsmbr_volume_t *volume = NULL;
	int result                = 0;

	/* Initialize test
	 */
	result = vsmbr_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_initialize(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libvsmbr_volume_open(
	          volume,
	          narrow_source,
	          LIBVSMBR_OPEN_READ,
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
	result = libvsmbr_volume_open(
	          NULL,
	          narrow_source,
	          LIBVSMBR_OPEN_READ,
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

	result = libvsmbr_volume_open(
	          volume,
	          NULL,
	          LIBVSMBR_OPEN_READ,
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

	result = libvsmbr_volume_open(
	          volume,
	          narrow_source,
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

	/* Test open with unsupported access flags
	 */
	result = libvsmbr_volume_open(
	          volume,
	          narrow_source,
	          0,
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

	result = libvsmbr_volume_open(
	          volume,
	          narrow_source,
	          LIBVSMBR_OPEN_WRITE,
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

	/* Test open when already opened
	 */
	result = libvsmbr_volume_open(
	          volume,
	          narrow_source,
	          LIBVSMBR_OPEN_READ,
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

	/* Clean up
	 */
	result = libvsmbr_volume_free(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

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
	if( volume != NULL )
	{
		libvsmbr_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libvsmbr_volume_open_wide function
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_volume_open_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error  = NULL;
	libvsmbr_volume_t *volume = NULL;
	int result                = 0;

	/* Initialize test
	 */
	result = vsmbr_test_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_initialize(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libvsmbr_volume_open_wide(
	          volume,
	          wide_source,
	          LIBVSMBR_OPEN_READ,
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
	result = libvsmbr_volume_open_wide(
	          NULL,
	          wide_source,
	          LIBVSMBR_OPEN_READ,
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

	result = libvsmbr_volume_open_wide(
	          volume,
	          NULL,
	          LIBVSMBR_OPEN_READ,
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

	result = libvsmbr_volume_open_wide(
	          volume,
	          wide_source,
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

	/* Test open with unsupported access flags
	 */
	result = libvsmbr_volume_open_wide(
	          volume,
	          wide_source,
	          0,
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

	result = libvsmbr_volume_open_wide(
	          volume,
	          wide_source,
	          LIBVSMBR_OPEN_WRITE,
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

	/* Test open when already opened
	 */
	result = libvsmbr_volume_open_wide(
	          volume,
	          wide_source,
	          LIBVSMBR_OPEN_READ,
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

	/* Clean up
	 */
	result = libvsmbr_volume_free(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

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
	if( volume != NULL )
	{
		libvsmbr_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libvsmbr_volume_open_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_volume_open_file_io_handle(
     const system_character_t *source )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libvsmbr_volume_t *volume        = NULL;
	size_t string_length             = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = libbfio_file_initialize(
	          &file_io_handle,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	string_length = system_string_length(
	                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbfio_file_set_name_wide(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#else
	result = libbfio_file_set_name(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#endif
	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_initialize(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libvsmbr_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBVSMBR_OPEN_READ,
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
	result = libvsmbr_volume_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBVSMBR_OPEN_READ,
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

	result = libvsmbr_volume_open_file_io_handle(
	          volume,
	          NULL,
	          LIBVSMBR_OPEN_READ,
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

	result = libvsmbr_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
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

	/* Test open when already opened
	 */
	result = libvsmbr_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBVSMBR_OPEN_READ,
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

	/* Clean up
	 */
	result = libvsmbr_volume_free(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
         "file_io_handle",
         file_io_handle );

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
	if( volume != NULL )
	{
		libvsmbr_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvsmbr_volume_close function
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_volume_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libvsmbr_volume_close(
	          NULL,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvsmbr_volume_open and libvsmbr_volume_close functions
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_volume_open_close(
     const system_character_t *source )
{
	libcerror_error_t *error  = NULL;
	libvsmbr_volume_t *volume = NULL;
	int result                = 0;

	/* Initialize test
	 */
	result = libvsmbr_volume_initialize(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libvsmbr_volume_open_wide(
	          volume,
	          source,
	          LIBVSMBR_OPEN_READ,
	          &error );
#else
	result = libvsmbr_volume_open(
	          volume,
	          source,
	          LIBVSMBR_OPEN_READ,
	          &error );
#endif

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_close(
	          volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close a second time to validate clean up on close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libvsmbr_volume_open_wide(
	          volume,
	          source,
	          LIBVSMBR_OPEN_READ,
	          &error );
#else
	result = libvsmbr_volume_open(
	          volume,
	          source,
	          LIBVSMBR_OPEN_READ,
	          &error );
#endif

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_close(
	          volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libvsmbr_volume_free(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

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
	if( volume != NULL )
	{
		libvsmbr_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvsmbr_volume_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_volume_signal_abort(
     libvsmbr_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvsmbr_volume_signal_abort(
	          volume,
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
	result = libvsmbr_volume_signal_abort(
	          NULL,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvsmbr_volume_get_bytes_per_sector function
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_volume_get_bytes_per_sector(
     libvsmbr_volume_t *volume )
{
	libcerror_error_t *error  = NULL;
	uint32_t bytes_per_sector = 0;
	int result                = 0;

	/* Test regular cases
	 */
	result = libvsmbr_volume_get_bytes_per_sector(
	          volume,
	          &bytes_per_sector,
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
	result = libvsmbr_volume_get_bytes_per_sector(
	          NULL,
	          &bytes_per_sector,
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

	result = libvsmbr_volume_get_bytes_per_sector(
	          volume,
	          NULL,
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

#if defined( HAVE_VSMBR_TEST_RWLOCK_HOOK )

	/* Test libvsmbr_volume_get_bytes_per_sector with pthread_rwlock_rdlock failing
	 */
	vsmbr_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libvsmbr_volume_get_bytes_per_sector(
	          volume,
	          &bytes_per_sector,
	          &error );

	if( vsmbr_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		vsmbr_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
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
#endif /* defined( HAVE_VSMBR_TEST_RWLOCK_HOOK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvsmbr_volume_get_disk_identity function
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_volume_get_disk_identity(
     void )
{
	uint8_t data[ 512 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libvsmbr_volume_t *volume        = NULL;
	void *memset_result              = NULL;
	uint32_t disk_identity           = 0;
	int result                       = 0;

	/* Set up a test master boot record
	 */
	memset_result = memory_set(
	                 data,
	                 0,
	                 sizeof( data ) );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	data[ 440 ] = 0x44;
	data[ 441 ] = 0x33;
	data[ 442 ] = 0x22;
	data[ 443 ] = 0x11;

	data[ 510 ] = 0x55;
	data[ 511 ] = 0xaa;

	/* Initialize test
	 */
	result = vsmbr_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          sizeof( data ),
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_initialize(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBVSMBR_OPEN_READ,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvsmbr_volume_get_disk_identity(
	          volume,
	          &disk_identity,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	VSMBR_TEST_ASSERT_EQUAL_UINT32(
	 "disk_identity",
	 disk_identity,
	 0x11223344 );

	/* Test error cases
	 */
	result = libvsmbr_volume_get_disk_identity(
	          NULL,
	          &disk_identity,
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

	result = libvsmbr_volume_get_disk_identity(
	          volume,
	          NULL,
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

#if defined( HAVE_VSMBR_TEST_RWLOCK_HOOK )

	/* Test libvsmbr_volume_get_disk_identity with pthread_rwlock_rdlock failing
	 */
	vsmbr_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libvsmbr_volume_get_disk_identity(
	          volume,
	          &disk_identity,
	          &error );

	if( vsmbr_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		vsmbr_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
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
#endif /* defined( HAVE_VSMBR_TEST_RWLOCK_HOOK ) */

	/* Clean up
	 */
	result = libvsmbr_volume_free(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = vsmbr_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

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
	if( volume != NULL )
	{
		libvsmbr_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvsmbr_volume_set_bytes_per_sector function
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_volume_set_bytes_per_sector(
     void )
{
	uint8_t data[ 512 ];
	uint8_t extended_data[ 1024 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libvsmbr_volume_t *volume        = NULL;
	void *memset_result              = NULL;
	uint32_t bytes_per_sector        = 0;
	int result                       = 0;

	/* Set up a test master boot record
	 */
	memset_result = memory_set(
	                 data,
	                 0,
	                 sizeof( data ) );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	data[ 510 ] = 0x55;
	data[ 511 ] = 0xaa;

	/* Initialize test
	 */
	result = vsmbr_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          sizeof( data ),
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_initialize(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBVSMBR_OPEN_READ,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libvsmbr_volume_set_bytes_per_sector(
	          volume,
	          512,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_get_bytes_per_sector(
	          volume,
	          &bytes_per_sector,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	VSMBR_TEST_ASSERT_EQUAL_UINT32(
	 "bytes_per_sector",
	 bytes_per_sector,
	 512 );

	result = libvsmbr_volume_set_bytes_per_sector(
	          volume,
	          4096,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_get_bytes_per_sector(
	          volume,
	          &bytes_per_sector,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	VSMBR_TEST_ASSERT_EQUAL_UINT32(
	 "bytes_per_sector",
	 bytes_per_sector,
	 4096 );

	/* Test error cases
	 */
	result = libvsmbr_volume_set_bytes_per_sector(
	          NULL,
	          512,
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

	result = libvsmbr_volume_set_bytes_per_sector(
	          volume,
	          777,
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

	/* Clean up
	 */
	result = libvsmbr_volume_free(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = vsmbr_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Set up a test master boot record with an extended partition entry
	 * so that the library sets the bytes per sector value
	 */
	memset_result = memory_set(
	                 extended_data,
	                 0,
	                 sizeof( extended_data ) );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	extended_data[ 450 ] = 0x05;
	extended_data[ 454 ] = 0x01;

	extended_data[ 510 ] = 0x55;
	extended_data[ 511 ] = 0xaa;

	extended_data[ 1022 ] = 0x55;
	extended_data[ 1023 ] = 0xaa;

	/* Initialize test
	 */
	result = vsmbr_test_open_file_io_handle(
	          &file_io_handle,
	          extended_data,
	          sizeof( extended_data ),
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_initialize(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBVSMBR_OPEN_READ,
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
	result = libvsmbr_volume_set_bytes_per_sector(
	          volume,
	          512,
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

	/* Clean up
	 */
	result = libvsmbr_volume_free(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = vsmbr_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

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
	if( volume != NULL )
	{
		libvsmbr_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvsmbr_volume_get_number_of_partitions function
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_volume_get_number_of_partitions(
     libvsmbr_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	int number_of_partitions = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvsmbr_volume_get_number_of_partitions(
	          volume,
	          &number_of_partitions,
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
	result = libvsmbr_volume_get_number_of_partitions(
	          NULL,
	          &number_of_partitions,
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

	result = libvsmbr_volume_get_number_of_partitions(
	          volume,
	          NULL,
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

#if defined( HAVE_VSMBR_TEST_RWLOCK_HOOK )

	/* Test libvsmbr_volume_get_number_of_partitions with pthread_rwlock_rdlock failing
	 */
	vsmbr_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libvsmbr_volume_get_number_of_partitions(
	          volume,
	          &number_of_partitions,
	          &error );

	if( vsmbr_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		vsmbr_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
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
#endif /* defined( HAVE_VSMBR_TEST_RWLOCK_HOOK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvsmbr_volume_get_partition_by_index function
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_volume_get_partition_by_index(
     libvsmbr_volume_t *volume )
{
	libcerror_error_t *error                 = NULL;
	libvsmbr_partition_t *partition_by_index = 0;
	int number_of_partitions                 = 0;
	int result                               = 0;

	/* Test regular cases
	 */
	result = libvsmbr_volume_get_number_of_partitions(
	          volume,
	          &number_of_partitions,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( number_of_partitions == 0 )
	{
		return( 1 );
	}
	result = libvsmbr_volume_get_partition_by_index(
	          volume,
	          0,
	          &partition_by_index,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "partition_by_index",
	 partition_by_index );

	result = libvsmbr_partition_free(
	          &partition_by_index,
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
	result = libvsmbr_volume_get_partition_by_index(
	          NULL,
	          0,
	          &partition_by_index,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "partition_by_index",
	 partition_by_index );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvsmbr_volume_get_partition_by_index(
	          volume,
	          -1,
	          &partition_by_index,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "partition_by_index",
	 partition_by_index );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvsmbr_volume_get_partition_by_index(
	          volume,
	          0,
	          NULL,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "partition_by_index",
	 partition_by_index );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_VSMBR_TEST_RWLOCK_HOOK )

	/* Test libvsmbr_volume_get_partition_by_index with pthread_rwlock_rdlock failing
	 */
	vsmbr_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = libvsmbr_volume_get_partition_by_index(
	          volume,
	          0,
	          &partition_by_index,
	          &error );

	if( vsmbr_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		vsmbr_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
	}
	else
	{
		VSMBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VSMBR_TEST_ASSERT_IS_NULL(
		 "partition_by_index",
		 partition_by_index );

		VSMBR_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_VSMBR_TEST_RWLOCK_HOOK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBVSMBR_DLL_IMPORT )

/* Tests the libvsmbr_internal_volume_open_read function
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_internal_volume_open_read(
     void )
{
	uint8_t invalid_data[ 512 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libvsmbr_volume_t *volume        = NULL;
	void *memset_result              = NULL;
	int result                       = 0;

	/* Initialize test
	 */
	memset_result = memory_set(
	                 invalid_data,
	                 0,
	                 sizeof( invalid_data ) );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = vsmbr_test_open_file_io_handle(
	          &file_io_handle,
	          invalid_data,
	          sizeof( invalid_data ),
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_initialize(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvsmbr_internal_volume_open_read(
	          NULL,
	          file_io_handle,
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

	result = libvsmbr_internal_volume_open_read(
	          (libvsmbr_internal_volume_t *) volume,
	          NULL,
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

	result = libvsmbr_internal_volume_open_read(
	          (libvsmbr_internal_volume_t *) volume,
	          file_io_handle,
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

#if defined( HAVE_VSMBR_TEST_MEMORY )

	/* Test libvsmbr_internal_volume_open_read with malloc failing in libvsmbr_boot_record_initialize
	 */
	vsmbr_test_malloc_attempts_before_fail = 0;

	result = libvsmbr_internal_volume_open_read(
	          (libvsmbr_internal_volume_t *) volume,
	          file_io_handle,
	          &error );

	if( vsmbr_test_malloc_attempts_before_fail != -1 )
	{
		vsmbr_test_malloc_attempts_before_fail = -1;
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
#endif /* defined( HAVE_VSMBR_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libvsmbr_volume_free(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = vsmbr_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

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
	if( volume != NULL )
	{
		libvsmbr_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvsmbr_internal_volume_read_partition_entries function
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_internal_volume_read_partition_entries(
     void )
{
	uint8_t test_data[ 4096 ];

	libbfio_handle_t *file_io_handle    = NULL;
	libcerror_error_t *error            = NULL;
	libvsmbr_boot_record_t *boot_record = NULL;
	libvsmbr_volume_t *volume           = NULL;
	void *memset_result                 = NULL;
	uint32_t bytes_per_sector           = 0;
	int result                          = 0;

	/* Test auto-detection of 1024-byte sector size via extended partition record
	 */
	memset_result = memory_set(
	                 test_data,
	                 0,
	                 sizeof( test_data ) );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* MBR at offset 0 with extended partition at LBA 2 (offset 2048 for 1024-byte sectors)
	 */
	test_data[ 450 ] = 0x05;

	byte_stream_copy_from_uint32_little_endian(
	 &( test_data[ 454 ] ),
	 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( test_data[ 458 ] ),
	 2 );

	test_data[ 510 ] = 0x55;
	test_data[ 511 ] = 0xaa;

	/* EBR at offset 2048 (LBA 2 * 1024)
	 */
	test_data[ 2048 + 510 ] = 0x55;
	test_data[ 2048 + 511 ] = 0xaa;

	result = vsmbr_test_open_file_io_handle(
	          &file_io_handle,
	          test_data,
	          sizeof( test_data ),
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_initialize(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBVSMBR_OPEN_READ,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_get_bytes_per_sector(
	          volume,
	          &bytes_per_sector,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_EQUAL_UINT32(
	 "bytes_per_sector",
	 bytes_per_sector,
	 1024 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_close(
	          volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases directly on libvsmbr_internal_volume_read_partition_entries
	 */
	result = libvsmbr_boot_record_initialize(
	          &boot_record,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "boot_record",
	 boot_record );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_internal_volume_read_partition_entries(
	          NULL,
	          file_io_handle,
	          0,
	          boot_record,
	          1,
	          0,
	          0,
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

	result = libvsmbr_internal_volume_read_partition_entries(
	          (libvsmbr_internal_volume_t *) volume,
	          file_io_handle,
	          0,
	          boot_record,
	          1,
	          0,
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

	result = libvsmbr_internal_volume_read_partition_entries(
	          (libvsmbr_internal_volume_t *) volume,
	          file_io_handle,
	          0,
	          boot_record,
	          1,
	          0,
	          LIBVSMBR_MAXIMUM_RECURSION_DEPTH + 1,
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

	result = libvsmbr_internal_volume_read_partition_entries(
	          (libvsmbr_internal_volume_t *) volume,
	          file_io_handle,
	          0,
	          NULL,
	          1,
	          0,
	          0,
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

	result = libvsmbr_boot_record_free(
	          &boot_record,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "boot_record",
	 boot_record );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = vsmbr_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test more than 1 extended partition entry in the same MBR
	 */
	memset_result = memory_set(
	                 test_data,
	                 0,
	                 sizeof( test_data ) );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	test_data[ 450 ]        = 0x05;
	test_data[ 454 ]        = 1;
	test_data[ 466 ]        = 0x0f;
	test_data[ 470 ]        = 2;
	test_data[ 510 ]        = 0x55;
	test_data[ 511 ]        = 0xaa;
	test_data[ 512 + 510 ]  = 0x55;
	test_data[ 512 + 511 ]  = 0xaa;

	result = vsmbr_test_open_file_io_handle(
	          &file_io_handle,
	          test_data,
	          sizeof( test_data ),
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBVSMBR_OPEN_READ,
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

	result = vsmbr_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test invalid extended partition record (missing signature)
	 */
	test_data[ 466 ]       = 0x00;
	test_data[ 512 + 510 ] = 0x00;
	test_data[ 512 + 511 ] = 0x00;

	result = vsmbr_test_open_file_io_handle(
	          &file_io_handle,
	          test_data,
	          sizeof( test_data ),
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBVSMBR_OPEN_READ,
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

	result = vsmbr_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test extended partition record pointing to offset 0
	 */
	( (libvsmbr_internal_volume_t *) volume )->io_handle->bytes_per_sector = 512;

	test_data[ 454 ] = 0;

	result = vsmbr_test_open_file_io_handle(
	          &file_io_handle,
	          test_data,
	          sizeof( test_data ),
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBVSMBR_OPEN_READ,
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

	result = vsmbr_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libvsmbr_volume_free(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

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
	if( boot_record != NULL )
	{
		libvsmbr_boot_record_free(
		 &boot_record,
		 NULL );
	}
	if( volume != NULL )
	{
		libvsmbr_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBVSMBR_DLL_IMPORT ) */

/* Sets a partition entry in a boot record of test image data and its boot signature
 */
static void vsmbr_test_volume_set_partition_entry(
             uint8_t *boot_record_data,
             int entry_index,
             uint8_t type,
             uint32_t start_address_lba,
             uint32_t number_of_sectors )
{
	uint8_t *entry_data = NULL;

	entry_data = &( boot_record_data[ 446 + ( entry_index * 16 ) ] );

	entry_data[ 4 ] = type;

	byte_stream_copy_from_uint32_little_endian(
	 &( entry_data[ 8 ] ),
	 start_address_lba );

	byte_stream_copy_from_uint32_little_endian(
	 &( entry_data[ 12 ] ),
	 number_of_sectors );

	boot_record_data[ 510 ] = 0x55;
	boot_record_data[ 511 ] = 0xaa;
}

/* Creates test image data with a primary partition and 3 logical partitions
 * The data needs to be able to hold at least 16 sectors
 * Returns 1 if successful or 0 if not
 */
static int vsmbr_test_volume_set_image_data(
            uint8_t *image_data,
            size_t image_data_size,
            uint32_t bytes_per_sector,
            uint8_t extended_partition_type )
{
	if( memory_set(
	     image_data,
	     0,
	     image_data_size ) == NULL )
	{
		return( 0 );
	}
	/* Master boot record with disk identity: 0x11223344
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 440 ] ),
	 0x11223344UL );

	vsmbr_test_volume_set_partition_entry(
	 image_data,
	 0,
	 0x83,
	 1,
	 1 );

	vsmbr_test_volume_set_partition_entry(
	 image_data,
	 1,
	 extended_partition_type,
	 2,
	 14 );

	/* Extended partition record in sector 2
	 * Inside an extended partition record type 0x0f is not an extended partition
	 */
	vsmbr_test_volume_set_partition_entry(
	 &( image_data[ 2 * bytes_per_sector ] ),
	 0,
	 0x0f,
	 1,
	 1 );

	vsmbr_test_volume_set_partition_entry(
	 &( image_data[ 2 * bytes_per_sector ] ),
	 1,
	 0x05,
	 3,
	 3 );

	/* Extended partition record in sector 5
	 */
	vsmbr_test_volume_set_partition_entry(
	 &( image_data[ 5 * bytes_per_sector ] ),
	 0,
	 0x07,
	 1,
	 2 );

	/* The start address of the next record is relative to the first extended
	 * partition record and not to the previous one
	 */
	vsmbr_test_volume_set_partition_entry(
	 &( image_data[ 5 * bytes_per_sector ] ),
	 1,
	 0x05,
	 7,
	 2 );

	/* Extended partition record in sector 9
	 */
	vsmbr_test_volume_set_partition_entry(
	 &( image_data[ 9 * bytes_per_sector ] ),
	 0,
	 0x0b,
	 1,
	 1 );

	/* Mark the first byte of every partition
	 */
	image_data[ 1 * bytes_per_sector ] = 'A';
	image_data[ 3 * bytes_per_sector ] = 'B';
	image_data[ 6 * bytes_per_sector ] = 'C';
	image_data[ 10 * bytes_per_sector ] = 'D';

	return( 1 );
}

/* Tests the values of the partitions of volumes with different sector sizes
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_volume_open_partition_values(
     void )
{
	static uint8_t image_data[ 16 * 4096 ];

	const uint32_t bytes_per_sector_values[ 4 ] = { 512, 1024, 2048, 4096 };
	const uint8_t expected_types[ 4 ]           = { 0x83, 0x0f, 0x07, 0x0b };
	const uint32_t expected_sectors[ 4 ]        = { 1, 3, 6, 10 };
	const uint32_t expected_sizes[ 4 ]          = { 1, 1, 2, 1 };
	const char expected_markers[ 4 ]            = { 'A', 'B', 'C', 'D' };
	uint8_t marker                              = 0;

	libbfio_handle_t *file_io_handle            = NULL;
	libcerror_error_t *error                    = NULL;
	libvsmbr_partition_t *partition             = NULL;
	libvsmbr_volume_t *volume                   = NULL;
	off64_t volume_offset                       = 0;
	size64_t size                               = 0;
	ssize_t read_count                          = 0;
	uint32_t bytes_per_sector                   = 0;
	uint32_t disk_identity                      = 0;
	uint8_t type                                = 0;
	int number_of_partitions                    = 0;
	int partition_index                         = 0;
	int result                                  = 0;
	int test_number                             = 0;

	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		result = vsmbr_test_volume_set_image_data(
		          image_data,
		          sizeof( image_data ),
		          bytes_per_sector_values[ test_number ],
		          (uint8_t) ( ( ( test_number % 2 ) == 0 ) ? 0x05 : 0x0f ) );

		VSMBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = vsmbr_test_open_file_io_handle(
		          &file_io_handle,
		          image_data,
		          sizeof( image_data ),
		          &error );

		VSMBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSMBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libvsmbr_volume_initialize(
		          &volume,
		          &error );

		VSMBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSMBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libvsmbr_volume_open_file_io_handle(
		          volume,
		          file_io_handle,
		          LIBVSMBR_OPEN_READ,
		          &error );

		VSMBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSMBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libvsmbr_volume_get_bytes_per_sector(
		          volume,
		          &bytes_per_sector,
		          &error );

		VSMBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSMBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		VSMBR_TEST_ASSERT_EQUAL_UINT32(
		 "bytes_per_sector",
		 bytes_per_sector,
		 bytes_per_sector_values[ test_number ] );

		result = libvsmbr_volume_get_disk_identity(
		          volume,
		          &disk_identity,
		          &error );

		VSMBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSMBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		VSMBR_TEST_ASSERT_EQUAL_UINT32(
		 "disk_identity",
		 disk_identity,
		 (uint32_t) 0x11223344UL );

		result = libvsmbr_volume_get_number_of_partitions(
		          volume,
		          &number_of_partitions,
		          &error );

		VSMBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSMBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		VSMBR_TEST_ASSERT_EQUAL_INT(
		 "number_of_partitions",
		 number_of_partitions,
		 4 );

		for( partition_index = 0;
		     partition_index < 4;
		     partition_index++ )
		{
			result = libvsmbr_volume_get_partition_by_index(
			          volume,
			          partition_index,
			          &partition,
			          &error );

			VSMBR_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			VSMBR_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			result = libvsmbr_partition_get_type(
			          partition,
			          &type,
			          &error );

			VSMBR_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			VSMBR_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			VSMBR_TEST_ASSERT_EQUAL_UINT8(
			 "type",
			 type,
			 expected_types[ partition_index ] );

			result = libvsmbr_partition_get_volume_offset(
			          partition,
			          &volume_offset,
			          &error );

			VSMBR_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			VSMBR_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			VSMBR_TEST_ASSERT_EQUAL_INT64(
			 "volume_offset",
			 volume_offset,
			 (int64_t) expected_sectors[ partition_index ] * bytes_per_sector );

			result = libvsmbr_partition_get_size(
			          partition,
			          &size,
			          &error );

			VSMBR_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			VSMBR_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			VSMBR_TEST_ASSERT_EQUAL_UINT64(
			 "size",
			 size,
			 (uint64_t) expected_sizes[ partition_index ] * bytes_per_sector );

			read_count = libvsmbr_partition_read_buffer(
			              partition,
			              &marker,
			              1,
			              &error );

			VSMBR_TEST_ASSERT_EQUAL_SSIZE(
			 "read_count",
			 read_count,
			 (ssize_t) 1 );

			VSMBR_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			VSMBR_TEST_ASSERT_EQUAL_UINT8(
			 "marker",
			 marker,
			 (uint8_t) expected_markers[ partition_index ] );

			result = libvsmbr_partition_free(
			          &partition,
			          &error );

			VSMBR_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			VSMBR_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}
		result = libvsmbr_volume_free(
		          &volume,
		          &error );

		VSMBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSMBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = vsmbr_test_close_file_io_handle(
		          &file_io_handle,
		          &error );

		VSMBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		VSMBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( partition != NULL )
	{
		libvsmbr_partition_free(
		 &partition,
		 NULL );
	}
	if( volume != NULL )
	{
		libvsmbr_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libvsmbr_volume functions with a file IO handle that fails
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_volume_file_io_handle_errors(
     void )
{
	uint8_t image_data[ 16 * 512 ];

	vsmbr_test_bfio_values_t values;

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libvsmbr_volume_t *volume        = NULL;
	void *memset_result              = NULL;
	int result                       = 0;

	/* Initialize test
	 */
	result = vsmbr_test_volume_set_image_data(
	          image_data,
	          sizeof( image_data ),
	          512,
	          0x05 );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memset_result = memory_set(
	                 &values,
	                 0,
	                 sizeof( vsmbr_test_bfio_values_t ) );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	values.data      = image_data;
	values.data_size = sizeof( image_data );

	result = vsmbr_test_initialize_failing_file_io_handle(
	          &file_io_handle,
	          &values,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_initialize(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open with invalid arguments
	 */
	result = libvsmbr_volume_open_file_io_handle(
	          volume,
	          NULL,
	          LIBVSMBR_OPEN_READ,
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

	result = libvsmbr_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          0,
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

	result = libvsmbr_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBVSMBR_OPEN_WRITE,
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

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "values.is_open",
	 values.is_open,
	 0 );

	/* Test open with libbfio_handle_is_open failing
	 */
	values.fail_is_open = 1;

	result = libvsmbr_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBVSMBR_OPEN_READ,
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

	values.fail_is_open = 0;

	/* Test that a handle opened by the library is closed when reading fails
	 */
	image_data[ 510 ] = 0;

	result = libvsmbr_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBVSMBR_OPEN_READ,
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

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "values.is_open",
	 values.is_open,
	 0 );

	image_data[ 510 ] = 0x55;

	/* Test close with libbfio_handle_close failing
	 */
	result = libvsmbr_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBVSMBR_OPEN_READ,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	values.fail_close = 1;

	result = libvsmbr_volume_close(
	          volume,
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

	values.fail_close = 0;

	/* Test free with libbfio_handle_close failing in libvsmbr_volume_close
	 */
	result = libvsmbr_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBVSMBR_OPEN_READ,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	values.fail_close = 1;

	result = libvsmbr_volume_free(
	          &volume,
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

	VSMBR_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	values.fail_close = 0;

#if defined( __GNUC__ ) && !defined( LIBVSMBR_DLL_IMPORT )

	/* Test close with libbfio_handle_free failing on a handle created by the library
	 * The handle is marked as created by the library to have the volume free it
	 */
	result = libvsmbr_volume_initialize(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBVSMBR_OPEN_READ,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	( (libvsmbr_internal_volume_t *) volume )->file_io_handle_created_in_library = 1;

	/* The volume takes over ownership of the handle
	 */
	file_io_handle   = NULL;
	values.fail_free = 1;

	result = libvsmbr_volume_close(
	          volume,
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

	result = libvsmbr_volume_free(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* defined( __GNUC__ ) && !defined( LIBVSMBR_DLL_IMPORT ) */

	/* Clean up
	 */
	if( volume != NULL )
	{
		result = libvsmbr_volume_free(
		          &volume,
		          &error );

		VSMBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSMBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( file_io_handle != NULL )
	{
		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		VSMBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSMBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libvsmbr_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_VSMBR_TEST_MEMORY )

/* Tests the libvsmbr_volume functions with memory functions that fail
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_volume_memory_errors(
     void )
{
	uint8_t image_data[ 16 * 512 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libvsmbr_partition_t *partition  = NULL;
	libvsmbr_volume_t *volume        = NULL;
	int result                       = 0;
	int test_number                  = 0;

	/* Initialize test
	 */
	result = vsmbr_test_volume_set_image_data(
	          image_data,
	          sizeof( image_data ),
	          512,
	          0x05 );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vsmbr_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          sizeof( image_data ),
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_initialize(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libvsmbr_volume_open_file_io_handle with malloc failing
	 */
	for( test_number = 0;
	     test_number < 128;
	     test_number++ )
	{
		vsmbr_test_malloc_attempts_before_fail = test_number;

		result = libvsmbr_volume_open_file_io_handle(
		          volume,
		          file_io_handle,
		          LIBVSMBR_OPEN_READ,
		          &error );

		if( vsmbr_test_malloc_attempts_before_fail != -1 )
		{
			vsmbr_test_malloc_attempts_before_fail = -1;

			break;
		}
		VSMBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VSMBR_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		/* Use a new volume for every test
		 */
		result = libvsmbr_volume_free(
		          &volume,
		          &error );

		VSMBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSMBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libvsmbr_volume_initialize(
		          &volume,
		          &error );

		VSMBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSMBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* The function succeeds when no memory function fails
	 */
	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libvsmbr_volume_get_partition_by_index with malloc failing
	 */
	for( test_number = 0;
	     test_number < 128;
	     test_number++ )
	{
		vsmbr_test_malloc_attempts_before_fail = test_number;

		result = libvsmbr_volume_get_partition_by_index(
		          volume,
		          0,
		          &partition,
		          &error );

		if( vsmbr_test_malloc_attempts_before_fail != -1 )
		{
			vsmbr_test_malloc_attempts_before_fail = -1;

			break;
		}
		VSMBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VSMBR_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		VSMBR_TEST_ASSERT_IS_NULL(
		 "partition",
		 partition );
	}
	/* The function succeeds when no memory function fails
	 */
	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_partition_free(
	          &partition,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libvsmbr_volume_close with memset failing in libvsmbr_io_handle_clear
	 */
	vsmbr_test_memset_attempts_before_fail = 0;

	result = libvsmbr_volume_close(
	          volume,
	          &error );

	if( vsmbr_test_memset_attempts_before_fail != -1 )
	{
		vsmbr_test_memset_attempts_before_fail = -1;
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
	result = libvsmbr_volume_free(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = vsmbr_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = vsmbr_test_create_synthetic_mbr_file(
	          _SYSTEM_STRING( "tmp_vsmbr_test_volume_memory.raw" ),
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_initialize(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libvsmbr_volume_open with malloc failing
	 */
	for( test_number = 0;
	     test_number < 128;
	     test_number++ )
	{
		vsmbr_test_malloc_attempts_before_fail = test_number;

		result = libvsmbr_volume_open(
		          volume,
		          "tmp_vsmbr_test_volume_memory.raw",
		          LIBVSMBR_OPEN_READ,
		          &error );

		if( vsmbr_test_malloc_attempts_before_fail != -1 )
		{
			vsmbr_test_malloc_attempts_before_fail = -1;

			break;
		}
		VSMBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VSMBR_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		/* Use a new volume for every test
		 */
		result = libvsmbr_volume_free(
		          &volume,
		          &error );

		VSMBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSMBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libvsmbr_volume_initialize(
		          &volume,
		          &error );

		VSMBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSMBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* The function succeeds when no memory function fails
	 */
	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_free(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	vsmbr_test_remove_file(
	 _SYSTEM_STRING( "tmp_vsmbr_test_volume_memory.raw" ) );

	return( 1 );

on_error:
	vsmbr_test_malloc_attempts_before_fail = -1;
	vsmbr_test_memset_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( partition != NULL )
	{
		libvsmbr_partition_free(
		 &partition,
		 NULL );
	}
	if( volume != NULL )
	{
		libvsmbr_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	vsmbr_test_remove_file(
	 _SYSTEM_STRING( "tmp_vsmbr_test_volume_memory.raw" ) );

	return( 0 );
}

#endif /* defined( HAVE_VSMBR_TEST_MEMORY ) */

#if defined( HAVE_VSMBR_TEST_RWLOCK_HOOK )

/* Tests the libvsmbr_volume functions with read/write lock functions that fail
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_volume_rwlock_errors(
     void )
{
	uint8_t image_data[ 16 * 512 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libvsmbr_volume_t *volume        = NULL;
	int result                       = 0;

#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )
	uint32_t value_32bit             = 0;
	int number_of_partitions         = 0;
#endif

	/* Initialize test
	 */
	result = vsmbr_test_volume_set_image_data(
	          image_data,
	          sizeof( image_data ),
	          512,
	          0x05 );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = vsmbr_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          sizeof( image_data ),
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_initialize(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libvsmbr_volume_open_file_io_handle with pthread_rwlock_wrlock failing
	 */
	vsmbr_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	result = libvsmbr_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBVSMBR_OPEN_READ,
	          &error );

	if( vsmbr_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		vsmbr_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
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
	result = libvsmbr_volume_free(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_initialize(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBVSMBR_OPEN_READ,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )

	/* Test libvsmbr_volume_get_bytes_per_sector with pthread_rwlock_unlock failing
	 */
	vsmbr_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libvsmbr_volume_get_bytes_per_sector(
	          volume,
	          &value_32bit,
	          &error );

	if( vsmbr_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		vsmbr_test_pthread_rwlock_unlock_attempts_before_fail = -1;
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
	/* Test libvsmbr_volume_get_disk_identity with pthread_rwlock_unlock failing
	 */
	vsmbr_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libvsmbr_volume_get_disk_identity(
	          volume,
	          &value_32bit,
	          &error );

	if( vsmbr_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		vsmbr_test_pthread_rwlock_unlock_attempts_before_fail = -1;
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
	/* Test libvsmbr_volume_get_number_of_partitions with pthread_rwlock_unlock failing
	 */
	vsmbr_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libvsmbr_volume_get_number_of_partitions(
	          volume,
	          &number_of_partitions,
	          &error );

	if( vsmbr_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		vsmbr_test_pthread_rwlock_unlock_attempts_before_fail = -1;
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
#endif /* defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK ) */

	/* Test libvsmbr_volume_close with pthread_rwlock_wrlock failing
	 */
	vsmbr_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	result = libvsmbr_volume_close(
	          volume,
	          &error );

	if( vsmbr_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		vsmbr_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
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
#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )

	/* Test libvsmbr_volume_close with pthread_rwlock_unlock failing
	 */
	vsmbr_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libvsmbr_volume_close(
	          volume,
	          &error );

	if( vsmbr_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		vsmbr_test_pthread_rwlock_unlock_attempts_before_fail = -1;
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
#endif /* defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK ) */

	result = libvsmbr_volume_free(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_initialize(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libvsmbr_volume_set_bytes_per_sector with pthread_rwlock_wrlock failing
	 */
	vsmbr_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	result = libvsmbr_volume_set_bytes_per_sector(
	          volume,
	          512,
	          &error );

	if( vsmbr_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		vsmbr_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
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
#if defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK )

	/* Test libvsmbr_volume_set_bytes_per_sector with pthread_rwlock_unlock failing
	 */
	vsmbr_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libvsmbr_volume_set_bytes_per_sector(
	          volume,
	          512,
	          &error );

	if( vsmbr_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		vsmbr_test_pthread_rwlock_unlock_attempts_before_fail = -1;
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
#endif /* defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK ) */

	/* Test libvsmbr_volume_free with pthread_rwlock_destroy failing
	 */
	vsmbr_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = libvsmbr_volume_free(
	          &volume,
	          &error );

	if( vsmbr_test_pthread_rwlock_destroy_attempts_before_fail != -1 )
	{
		vsmbr_test_pthread_rwlock_destroy_attempts_before_fail = -1;
	}
	else
	{
		VSMBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VSMBR_TEST_ASSERT_IS_NULL(
		 "volume",
		 volume );

		VSMBR_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	result = vsmbr_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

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
	if( volume != NULL )
	{
		libvsmbr_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_VSMBR_TEST_RWLOCK_HOOK ) */

#if defined( __GNUC__ ) && !defined( LIBVSMBR_DLL_IMPORT )

/* Tests the libvsmbr_volume functions with invalid internal values and extended partition records
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_internal_volume_errors(
     void )
{
	uint8_t image_data[ 16 * 512 ];

	libbfio_handle_t *file_io_handle    = NULL;
	libcerror_error_t *error            = NULL;
	libvsmbr_boot_record_t *boot_record = NULL;
	libcdata_array_t *partitions        = NULL;
	libvsmbr_io_handle_t *io_handle     = NULL;
	libvsmbr_partition_t *partition     = NULL;
	libvsmbr_volume_t *volume           = NULL;
	uint32_t value_32bit                = 0;
	int result                          = 0;

	/* Initialize test
	 */
	result = vsmbr_test_volume_set_image_data(
	          image_data,
	          sizeof( image_data ),
	          512,
	          0x05 );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvsmbr_volume_initialize(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test functions with a volume without an IO handle
	 */
	io_handle = ( (libvsmbr_internal_volume_t *) volume )->io_handle;

	( (libvsmbr_internal_volume_t *) volume )->io_handle = NULL;

	result = libvsmbr_volume_signal_abort(
	          volume,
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

	result = libvsmbr_volume_get_bytes_per_sector(
	          volume,
	          &value_32bit,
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

	result = libvsmbr_volume_set_bytes_per_sector(
	          volume,
	          512,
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

	( (libvsmbr_internal_volume_t *) volume )->io_handle = io_handle;

	/* Test libvsmbr_volume_close with libcdata_array_empty failing
	 */
	result = vsmbr_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          sizeof( image_data ),
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBVSMBR_OPEN_READ,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	partitions = ( (libvsmbr_internal_volume_t *) volume )->partitions;

	( (libvsmbr_internal_volume_t *) volume )->partitions = NULL;

	result = libvsmbr_volume_close(
	          volume,
	          &error );

	( (libvsmbr_internal_volume_t *) volume )->partitions = partitions;

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = vsmbr_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libvsmbr_volume_get_partition_by_index with partition value already set
	 */
	partition = (libvsmbr_partition_t *) 0x12345678UL;

	result = libvsmbr_volume_get_partition_by_index(
	          volume,
	          0,
	          &partition,
	          &error );

	partition = NULL;

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libvsmbr_volume_free(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_initialize(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test an invalid second extended partition record, a missing boot signature
	 */
	image_data[ ( 5 * 512 ) + 510 ] = 0;

	result = vsmbr_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          sizeof( image_data ),
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBVSMBR_OPEN_READ,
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

	result = libvsmbr_volume_free(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_initialize(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test extended partition records that refer to each other, which
	 * is stopped by the maximum recursion depth
	 */
	image_data[ ( 5 * 512 ) + 510 ] = 0x55;

	vsmbr_test_volume_set_partition_entry(
	 &( image_data[ 5 * 512 ] ),
	 1,
	 0x05,
	 0,
	 2 );

	result = libvsmbr_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBVSMBR_OPEN_READ,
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

	result = vsmbr_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_volume_free(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libvsmbr_internal_volume_read_partition_entries with missing partition entries
	 */
	result = libvsmbr_volume_initialize(
	          &volume,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_boot_record_initialize(
	          &boot_record,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_resize(
	          boot_record->partition_entries,
	          4,
	          NULL,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_internal_volume_read_partition_entries(
	          (libvsmbr_internal_volume_t *) volume,
	          NULL,
	          0,
	          boot_record,
	          1,
	          0,
	          0,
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

	result = libvsmbr_boot_record_free(
	          &boot_record,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_VSMBR_TEST_MEMORY )

	/* Test libvsmbr_internal_volume_read_partition_entries with realloc failing
	 * in libcdata_array_append_entry, the partitions array is filled up to its
	 * allocated number of entries first
	 */
	result = vsmbr_test_volume_set_image_data(
	          image_data,
	          sizeof( image_data ),
	          512,
	          0x00 );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libvsmbr_boot_record_initialize(
	          &boot_record,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsmbr_boot_record_read_data(
	          boot_record,
	          image_data,
	          512,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_resize(
	          ( (libvsmbr_internal_volume_t *) volume )->partitions,
	          16,
	          NULL,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	vsmbr_test_realloc_attempts_before_fail = 0;

	result = libvsmbr_internal_volume_read_partition_entries(
	          (libvsmbr_internal_volume_t *) volume,
	          NULL,
	          0,
	          boot_record,
	          1,
	          0,
	          0,
	          &error );

	if( vsmbr_test_realloc_attempts_before_fail != -1 )
	{
		vsmbr_test_realloc_attempts_before_fail = -1;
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
	result = libvsmbr_boot_record_free(
	          &boot_record,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* defined( HAVE_VSMBR_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libvsmbr_volume_free(
	          &volume,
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
	if( boot_record != NULL )
	{
		libvsmbr_boot_record_free(
		 &boot_record,
		 NULL );
	}
	if( volume != NULL )
	{
		libvsmbr_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBVSMBR_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libvsmbr_volume_t *volume        = NULL;
	system_character_t *source       = NULL;
	system_integer_t option          = 0;
	size_t string_length             = 0;
	int has_temp_file                = 0;
	int result                       = 0;

	while( ( option = vsmbr_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
	if( source == NULL )
	{
		result = vsmbr_test_create_synthetic_mbr_file(
		          _SYSTEM_STRING( "tmp_vsmbr_test_volume.raw" ),
		          &error );

		VSMBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSMBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		source        = _SYSTEM_STRING( "tmp_vsmbr_test_volume.raw" );
		has_temp_file = 1;
	}
#if defined( HAVE_DEBUG_OUTPUT ) && defined( VSMBR_TEST_VOLUME_VERBOSE )
	libvsmbr_notify_set_verbose(
	 1 );
	libvsmbr_notify_set_stream(
	 stderr,
	 NULL );
#endif

	VSMBR_TEST_RUN(
	 "libvsmbr_volume_initialize",
	 vsmbr_test_volume_initialize );

	VSMBR_TEST_RUN(
	 "libvsmbr_volume_free",
	 vsmbr_test_volume_free );

	VSMBR_TEST_RUN(
	 "libvsmbr_volume_get_disk_identity",
	 vsmbr_test_volume_get_disk_identity );

	VSMBR_TEST_RUN(
	 "libvsmbr_volume_set_bytes_per_sector",
	 vsmbr_test_volume_set_bytes_per_sector );

	VSMBR_TEST_RUN(
	 "libvsmbr_volume_open_partition_values",
	 vsmbr_test_volume_open_partition_values );

	VSMBR_TEST_RUN(
	 "libvsmbr_volume_file_io_handle_errors",
	 vsmbr_test_volume_file_io_handle_errors );

#if defined( HAVE_VSMBR_TEST_MEMORY )

	VSMBR_TEST_RUN(
	 "libvsmbr_volume_memory_errors",
	 vsmbr_test_volume_memory_errors );

#endif /* defined( HAVE_VSMBR_TEST_MEMORY ) */

#if defined( HAVE_VSMBR_TEST_RWLOCK_HOOK )

	VSMBR_TEST_RUN(
	 "libvsmbr_volume_rwlock_errors",
	 vsmbr_test_volume_rwlock_errors );

#endif /* defined( HAVE_VSMBR_TEST_RWLOCK_HOOK ) */

#if defined( __GNUC__ ) && !defined( LIBVSMBR_DLL_IMPORT )

	VSMBR_TEST_RUN(
	 "libvsmbr_internal_volume_errors",
	 vsmbr_test_internal_volume_errors );

#endif /* defined( __GNUC__ ) && !defined( LIBVSMBR_DLL_IMPORT ) */

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( source != NULL )
	{
		result = libbfio_file_initialize(
		          &file_io_handle,
		          &error );

		VSMBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSMBR_TEST_ASSERT_IS_NOT_NULL(
		 "file_io_handle",
		 file_io_handle );

		VSMBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		string_length = system_string_length(
		                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_set_name_wide(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#else
		result = libbfio_file_set_name(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#endif
		VSMBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSMBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libvsmbr_check_volume_signature_file_io_handle(
		          file_io_handle,
		          &error );

		VSMBR_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VSMBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( result != 0 )
	{
		VSMBR_TEST_RUN_WITH_ARGS(
		 "libvsmbr_volume_open",
		 vsmbr_test_volume_open,
		 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		VSMBR_TEST_RUN_WITH_ARGS(
		 "libvsmbr_volume_open_wide",
		 vsmbr_test_volume_open_wide,
		 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		VSMBR_TEST_RUN_WITH_ARGS(
		 "libvsmbr_volume_open_file_io_handle",
		 vsmbr_test_volume_open_file_io_handle,
		 source );

		VSMBR_TEST_RUN(
		 "libvsmbr_volume_close",
		 vsmbr_test_volume_close );

		VSMBR_TEST_RUN_WITH_ARGS(
		 "libvsmbr_volume_open_close",
		 vsmbr_test_volume_open_close,
		 source );

		/* Initialize volume for tests
		 */
		result = vsmbr_test_volume_open_source(
		          &volume,
		          file_io_handle,
		          &error );

		VSMBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSMBR_TEST_ASSERT_IS_NOT_NULL(
		 "volume",
		 volume );

		VSMBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		VSMBR_TEST_RUN_WITH_ARGS(
		 "libvsmbr_volume_signal_abort",
		 vsmbr_test_volume_signal_abort,
		 volume );

#if defined( __GNUC__ ) && !defined( LIBVSMBR_DLL_IMPORT )

		VSMBR_TEST_RUN(
		 "libvsmbr_internal_volume_open_read",
		 vsmbr_test_internal_volume_open_read );

		VSMBR_TEST_RUN(
		 "libvsmbr_internal_volume_read_partition_entries",
		 vsmbr_test_internal_volume_read_partition_entries );

#endif /* defined( __GNUC__ ) && !defined( LIBVSMBR_DLL_IMPORT ) */

		VSMBR_TEST_RUN_WITH_ARGS(
		 "libvsmbr_volume_get_bytes_per_sector",
		 vsmbr_test_volume_get_bytes_per_sector,
		 volume );

		VSMBR_TEST_RUN_WITH_ARGS(
		 "libvsmbr_volume_get_number_of_partitions",
		 vsmbr_test_volume_get_number_of_partitions,
		 volume );

		VSMBR_TEST_RUN_WITH_ARGS(
		 "libvsmbr_volume_get_partition_by_index",
		 vsmbr_test_volume_get_partition_by_index,
		 volume );

		/* Clean up
		 */
		result = vsmbr_test_volume_close_source(
		          &volume,
		          &error );

		VSMBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		VSMBR_TEST_ASSERT_IS_NULL(
		 "volume",
		 volume );

		VSMBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( file_io_handle != NULL )
	{
		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		VSMBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSMBR_TEST_ASSERT_IS_NULL(
		 "file_io_handle",
		 file_io_handle );

		VSMBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	if( has_temp_file != 0 )
	{
		vsmbr_test_remove_file(
		 _SYSTEM_STRING( "tmp_vsmbr_test_volume.raw" ) );
	}
	return( EXIT_SUCCESS );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libvsmbr_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( has_temp_file != 0 )
	{
		vsmbr_test_remove_file(
		 _SYSTEM_STRING( "tmp_vsmbr_test_volume.raw" ) );
	}
	return( EXIT_FAILURE );
}

