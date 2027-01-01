/*
 * Tools info_handle type test program
 *
 * Copyright (C) 2009-2026, Joachim Metz <joachim.metz@gmail.com>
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vsmbr_test_libcerror.h"
#include "vsmbr_test_macros.h"
#include "vsmbr_test_memory.h"
#include "vsmbr_test_rwlock.h"
#include "vsmbr_test_unused.h"

#include "../vsmbrtools/info_handle.h"

#if defined( __GNUC__ ) && !defined( LIBVSMBR_DLL_IMPORT )
#include "../libvsmbr/libvsmbr_volume.h"
#endif

/* Creates a synthetic MBR image file for info_handle tests
 * Returns 1 if successful or -1 on error
 */
static int vsmbr_test_tools_info_handle_create_image_file(
            const system_character_t *filename )
{
	uint8_t image_data[ 2048 ];

	FILE *file_stream  = NULL;
	size_t write_count = 0;

	if( memory_set(
	     image_data,
	     0,
	     sizeof( image_data ) ) == NULL )
	{
		return( -1 );
	}
	/* Disk identity: 0x11223344
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 440 ] ),
	 0x11223344UL );

	/* Primary partition 1: Linux (0x83), LBA 1, 2 sectors
	 */
	image_data[ 446 ] = 0x80;
	image_data[ 450 ] = 0x83;

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 454 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 458 ] ),
	 2 );

	image_data[ 510 ] = 0x55;
	image_data[ 511 ] = 0xaa;

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	file_stream = file_stream_open_wide(
	               filename,
	               _SYSTEM_STRING( "wb" ) );
#else
	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_BINARY_OPEN_WRITE );
#endif
	if( file_stream == NULL )
	{
		return( -1 );
	}
	write_count = file_stream_write(
	               file_stream,
	               image_data,
	               sizeof( image_data ) );

	if( file_stream_close(
	     file_stream ) != 0 )
	{
		return( -1 );
	}
	if( write_count != sizeof( image_data ) )
	{
		return( -1 );
	}
	return( 1 );
}

/* Tests the vsmbrtools_system_string_copy_from_64_bit_in_decimal function
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_tools_system_string_copy_from_64_bit_in_decimal(
     void )
{
	libcerror_error_t *error = NULL;
	uint64_t value_64bit     = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = vsmbrtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "512" ),
	          4,
	          &value_64bit,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 512 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = vsmbrtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "+4096" ),
	          6,
	          &value_64bit,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 4096 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = vsmbrtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "-1" ),
	          3,
	          &value_64bit,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) -1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = vsmbrtools_system_string_copy_from_64_bit_in_decimal(
	          NULL,
	          4,
	          &value_64bit,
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

	result = vsmbrtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "512" ),
	          (size_t) SSIZE_MAX + 1,
	          &value_64bit,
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

	result = vsmbrtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "512" ),
	          4,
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

	result = vsmbrtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "1234567890123456789012" ),
	          23,
	          &value_64bit,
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

	result = vsmbrtools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "51a" ),
	          4,
	          &value_64bit,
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

/* Tests the info_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_tools_info_handle_initialize(
     void )
{
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_VSMBR_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_initialize(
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

	info_handle = (info_handle_t *) 0x12345678UL;

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	info_handle = NULL;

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
		/* Test info_handle_initialize with malloc failing
		 */
		vsmbr_test_malloc_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( vsmbr_test_malloc_attempts_before_fail != -1 )
		{
			vsmbr_test_malloc_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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
		/* Test info_handle_initialize with memset failing
		 */
		vsmbr_test_memset_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( vsmbr_test_memset_attempts_before_fail != -1 )
		{
			vsmbr_test_memset_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_free function
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_tools_info_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = info_handle_free(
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

/* Tests the info_handle_signal_abort and info_handle_set_bytes_per_sector functions
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_tools_info_handle_signal_abort(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_signal_abort(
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

	result = info_handle_set_bytes_per_sector(
	          NULL,
	          _SYSTEM_STRING( "512" ),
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

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_set_bytes_per_sector(
	          info_handle,
	          _SYSTEM_STRING( "512" ),
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_set_bytes_per_sector(
	          info_handle,
	          _SYSTEM_STRING( "1024" ),
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_set_bytes_per_sector(
	          info_handle,
	          _SYSTEM_STRING( "2048" ),
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_set_bytes_per_sector(
	          info_handle,
	          _SYSTEM_STRING( "4096" ),
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test invalid bytes per sector values
	 */
	result = info_handle_set_bytes_per_sector(
	          info_handle,
	          _SYSTEM_STRING( "128" ),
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

	result = info_handle_set_bytes_per_sector(
	          info_handle,
	          _SYSTEM_STRING( "abc" ),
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

	result = info_handle_free(
	          &info_handle,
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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_partition_type_fprint function
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_tools_info_handle_partition_type_fprint(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	FILE *notify_stream        = NULL;
	int partition_type         = 0;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_partition_type_fprint(
	          NULL,
	          0x00,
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

	/* Test regular cases for all 256 partition type values
	 */
	notify_stream = tmpfile();

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	info_handle->notify_stream = notify_stream;

	for( partition_type = 0;
	     partition_type < 256;
	     partition_type++ )
	{
		result = info_handle_partition_type_fprint(
		          info_handle,
		          (uint8_t) partition_type,
		          &error );

		VSMBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSMBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = info_handle_free(
	          &info_handle,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	fclose(
	 notify_stream );

	notify_stream = NULL;

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		fclose(
		 notify_stream );
	}
	return( 0 );
}

/* Tests the info_handle_open_input, info_handle_close_input,
 * info_handle_partition_fprint and info_handle_partitions_fprint functions
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_tools_info_handle_open_close_fprint(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	FILE *notify_stream        = NULL;
	int result                 = 0;

	/* Test error cases with NULL handle
	 */
	result = info_handle_open_input(
	          NULL,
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

	result = info_handle_close_input(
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

	result = info_handle_partition_fprint(
	          NULL,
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

	result = info_handle_partitions_fprint(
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

	/* Create synthetic MBR image file
	 */
	result = vsmbr_test_tools_info_handle_create_image_file(
	          _SYSTEM_STRING( "tmp_vsmbr_test_tools_info_handle.raw" ) );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	notify_stream = tmpfile();

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	info_handle->notify_stream = notify_stream;

	/* Test error cases on initialized handle
	 */
	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "vsmbr_test_tools_info_handle_nonexistent" ),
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

	result = info_handle_close_input(
	          info_handle,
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

	result = info_handle_partition_fprint(
	          info_handle,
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

	/* Test opening, printing partitions, and closing synthetic image
	 */
	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "tmp_vsmbr_test_tools_info_handle.raw" ),
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_partitions_fprint(
	          info_handle,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_close_input(
	          info_handle,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	fclose(
	 notify_stream );

	notify_stream = NULL;

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	_wremove(
	 _SYSTEM_STRING( "tmp_vsmbr_test_tools_info_handle.raw" ) );
#else
	remove(
	 "tmp_vsmbr_test_tools_info_handle.raw" );
#endif

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		fclose(
		 notify_stream );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	_wremove(
	 _SYSTEM_STRING( "tmp_vsmbr_test_tools_info_handle.raw" ) );
#else
	remove(
	 "tmp_vsmbr_test_tools_info_handle.raw" );
#endif
	return( 0 );
}

/* Tests the info_handle functions with functions of the input volume that fail
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_tools_info_handle_volume_errors(
     void )
{
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	FILE *notify_stream             = NULL;
	int result                      = 0;

#if defined( __GNUC__ ) && !defined( LIBVSMBR_DLL_IMPORT )
	libvsmbr_io_handle_t *io_handle = NULL;
#endif

#if defined( HAVE_VSMBR_TEST_RWLOCK_HOOK )
	int test_number                 = 0;
#endif

	/* Initialize test
	 */
	result = vsmbr_test_tools_info_handle_create_image_file(
	          _SYSTEM_STRING( "tmp_vsmbr_test_tools_info_handle_errors.raw" ) );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	notify_stream = tmpfile();

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	info_handle->notify_stream = notify_stream;

	/* Test info_handle_open_input with an unsupported bytes per sector value
	 */
	info_handle->bytes_per_sector = 256;

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "tmp_vsmbr_test_tools_info_handle_errors.raw" ),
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

	info_handle->bytes_per_sector = 512;

#if defined( __GNUC__ ) && !defined( LIBVSMBR_DLL_IMPORT )

	/* Test info_handle_signal_abort with libvsmbr_volume_signal_abort failing
	 */
	io_handle = ( (libvsmbr_internal_volume_t *) info_handle->input_volume )->io_handle;

	( (libvsmbr_internal_volume_t *) info_handle->input_volume )->io_handle = NULL;

	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	( (libvsmbr_internal_volume_t *) info_handle->input_volume )->io_handle = io_handle;

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#endif /* defined( __GNUC__ ) && !defined( LIBVSMBR_DLL_IMPORT ) */

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "tmp_vsmbr_test_tools_info_handle_errors.raw" ),
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_VSMBR_TEST_RWLOCK_HOOK )

	/* Test info_handle_partitions_fprint with pthread_rwlock_rdlock failing
	 */
	for( test_number = 0;
	     test_number < 32;
	     test_number++ )
	{
		vsmbr_test_pthread_rwlock_rdlock_attempts_before_fail = test_number;

		result = info_handle_partitions_fprint(
		          info_handle,
		          &error );

		if( vsmbr_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
		{
			vsmbr_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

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
	}
	/* The function succeeds when no lock function fails
	 */
	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test info_handle_partitions_fprint with pthread_rwlock_destroy failing in libvsmbr_partition_free
	 */
	vsmbr_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = info_handle_partitions_fprint(
	          info_handle,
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

		VSMBR_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_VSMBR_TEST_RWLOCK_HOOK ) */

	result = info_handle_close_input(
	          info_handle,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_VSMBR_TEST_RWLOCK_HOOK )

	/* Test info_handle_free with pthread_rwlock_destroy failing in libvsmbr_volume_free
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSMBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	vsmbr_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = info_handle_free(
	          &info_handle,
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
		 "info_handle",
		 info_handle );

		VSMBR_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_VSMBR_TEST_RWLOCK_HOOK ) */

	fclose(
	 notify_stream );

	notify_stream = NULL;

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	_wremove(
	 _SYSTEM_STRING( "tmp_vsmbr_test_tools_info_handle_errors.raw" ) );
#else
	remove(
	 "tmp_vsmbr_test_tools_info_handle_errors.raw" );
#endif

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		fclose(
		 notify_stream );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	_wremove(
	 _SYSTEM_STRING( "tmp_vsmbr_test_tools_info_handle_errors.raw" ) );
#else
	remove(
	 "tmp_vsmbr_test_tools_info_handle_errors.raw" );
#endif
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
	 "vsmbrtools_system_string_copy_from_64_bit_in_decimal",
	 vsmbr_test_tools_system_string_copy_from_64_bit_in_decimal );

	VSMBR_TEST_RUN(
	 "info_handle_initialize",
	 vsmbr_test_tools_info_handle_initialize );

	VSMBR_TEST_RUN(
	 "info_handle_free",
	 vsmbr_test_tools_info_handle_free );

	VSMBR_TEST_RUN(
	 "info_handle_signal_abort",
	 vsmbr_test_tools_info_handle_signal_abort );

	VSMBR_TEST_RUN(
	 "info_handle_partition_type_fprint",
	 vsmbr_test_tools_info_handle_partition_type_fprint );

	VSMBR_TEST_RUN(
	 "info_handle_open_close_fprint",
	 vsmbr_test_tools_info_handle_open_close_fprint );

	VSMBR_TEST_RUN(
	 "info_handle_volume_errors",
	 vsmbr_test_tools_info_handle_volume_errors );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

