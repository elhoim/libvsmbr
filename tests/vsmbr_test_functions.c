/*
 * Functions for testing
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
#include "vsmbr_test_libbfio.h"
#include "vsmbr_test_libcerror.h"
#include "vsmbr_test_libclocale.h"
#include "vsmbr_test_libuna.h"
#include "vsmbr_test_unused.h"

/* Retrieves source as a narrow string
 * Returns 1 if successful or -1 on error
 */
int vsmbr_test_get_narrow_source(
     const system_character_t *source,
     char *narrow_string,
     size_t narrow_string_size,
     libcerror_error_t **error )
{
	static char *function     = "vsmbr_test_get_narrow_source";
	size_t narrow_source_size = 0;
	size_t source_length      = 0;

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	int result                = 0;
#endif

	if( source == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid source.",
		 function );

		return( -1 );
	}
	if( narrow_string == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid narrow string.",
		 function );

		return( -1 );
	}
	if( narrow_string_size > (size_t) SSIZE_MAX )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_EXCEEDS_MAXIMUM,
		 "%s: invalid narrow string size value exceeds maximum.",
		 function );

		return( -1 );
	}
	source_length = system_string_length(
	                 source );

	if( source_length > (size_t) ( SSIZE_MAX - 1 ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS,
		 "%s: invalid source length value out of bounds.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf8_string_size_from_utf32(
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          &narrow_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf8_string_size_from_utf16(
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          &narrow_source_size,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_byte_stream_size_from_utf32(
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &narrow_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_byte_stream_size_from_utf16(
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &narrow_source_size,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to determine narrow string size.",
		 function );

		return( -1 );
	}
#else
	narrow_source_size = source_length + 1;

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	if( narrow_string_size < narrow_source_size )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL,
		 "%s: narrow string too small.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf8_string_copy_from_utf32(
		          (libuna_utf8_character_t *) narrow_string,
		          narrow_string_size,
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf8_string_copy_from_utf16(
		          (libuna_utf8_character_t *) narrow_string,
		          narrow_string_size,
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_byte_stream_copy_from_utf32(
		          (uint8_t *) narrow_string,
		          narrow_string_size,
		          libclocale_codepage,
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_byte_stream_copy_from_utf16(
		          (uint8_t *) narrow_string,
		          narrow_string_size,
		          libclocale_codepage,
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to set narrow string.",
		 function );

		return( -1 );
	}
#else
	if( system_string_copy(
	     narrow_string,
	     source,
	     source_length ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_COPY_FAILED,
		 "%s: unable to set narrow string.",
		 function );

		return( -1 );
	}
	narrow_string[ source_length ] = 0;

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	return( 1 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Retrieves source as a wide string
 * Returns 1 if successful or -1 on error
 */
int vsmbr_test_get_wide_source(
     const system_character_t *source,
     wchar_t *wide_string,
     size_t wide_string_size,
     libcerror_error_t **error )
{
	static char *function   = "vsmbr_test_get_wide_source";
	size_t wide_source_size = 0;
	size_t source_length    = 0;

#if !defined( HAVE_WIDE_SYSTEM_CHARACTER )
	int result              = 0;
#endif

	if( source == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid source.",
		 function );

		return( -1 );
	}
	if( wide_string == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid wide string.",
		 function );

		return( -1 );
	}
	if( wide_string_size > (size_t) SSIZE_MAX )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_EXCEEDS_MAXIMUM,
		 "%s: invalid wide string size value exceeds maximum.",
		 function );

		return( -1 );
	}
	source_length = system_string_length(
	                 source );

	if( source_length > (size_t) ( SSIZE_MAX - 1 ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS,
		 "%s: invalid source length value out of bounds.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	wide_source_size = source_length + 1;
#else
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_size_from_utf8(
		          (libuna_utf8_character_t *) source,
		          source_length + 1,
		          &wide_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_size_from_utf8(
		          (libuna_utf8_character_t *) source,
		          source_length + 1,
		          &wide_source_size,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_size_from_byte_stream(
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &wide_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_size_from_byte_stream(
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &wide_source_size,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to determine wide string size.",
		 function );

		return( -1 );
	}
#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	if( wide_string_size < wide_source_size )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL,
		 "%s: wide string too small.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( system_string_copy(
	     wide_string,
	     source,
	     source_length ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_COPY_FAILED,
		 "%s: unable to set wide string.",
		 function );

		return( -1 );
	}
	wide_string[ source_length ] = 0;
#else
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_copy_from_utf8(
		          (libuna_utf32_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
		          source_length + 1,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_copy_from_utf8(
		          (libuna_utf16_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
		          source_length + 1,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_copy_from_byte_stream(
		          (libuna_utf32_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_copy_from_byte_stream(
		          (libuna_utf16_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to set wide string.",
		 function );

		return( -1 );
	}

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	return( 1 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Creates a file IO handle for test data
 * Returns 1 if successful or -1 on error
 */
int vsmbr_test_open_file_io_handle(
     libbfio_handle_t **file_io_handle,
     uint8_t *data,
     size_t data_size,
     libcerror_error_t **error )
{
	static char *function = "vsmbr_test_open_file_io_handle";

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
	if( libbfio_memory_range_initialize(
	     file_io_handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to create file IO handle.",
		 function );

		goto on_error;
	}
	if( libbfio_memory_range_set(
	     *file_io_handle,
	     data,
	     data_size,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
		 "%s: unable to set memory range of file IO handle.",
		 function );

		goto on_error;
	}
	if( libbfio_handle_open(
	     *file_io_handle,
	     LIBBFIO_OPEN_READ,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open file IO handle.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *file_io_handle != NULL )
	{
		libbfio_handle_free(
		 file_io_handle,
		 NULL );
	}
	return( -1 );
}

/* Closes a file IO handle for test data
 * Returns 0 if successful or -1 on error
 */
int vsmbr_test_close_file_io_handle(
     libbfio_handle_t **file_io_handle,
     libcerror_error_t **error )
{
	static char *function = "vsmbr_test_close_file_io_handle";
	int result            = 0;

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
	if( libbfio_handle_close(
	     *file_io_handle,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close file IO handle.",
		 function );

		result = -1;
	}
	if( libbfio_handle_free(
	     file_io_handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free file IO handle.",
		 function );

		result = -1;
	}
	return( result );
}

/* Frees the values of a test file IO handle, the values themselves are owned by the caller
 * Returns 1 if successful or -1 on error
 */
static int vsmbr_test_bfio_values_free(
           intptr_t **io_handle,
           libcerror_error_t **error )
{
	static char *function = "vsmbr_test_bfio_values_free";
	int result            = 1;

	if( ( (vsmbr_test_bfio_values_t *) *io_handle )->fail_free != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free values.",
		 function );

		result = -1;
	}
	*io_handle = NULL;

	return( result );
}

/* Opens a test file IO handle
 * Returns 1 if successful or -1 on error
 */
static int vsmbr_test_bfio_values_open(
           intptr_t *io_handle,
           int access_flags VSMBR_TEST_ATTRIBUTE_UNUSED,
           libcerror_error_t **error VSMBR_TEST_ATTRIBUTE_UNUSED )
{
	VSMBR_TEST_UNREFERENCED_PARAMETER( access_flags )
	VSMBR_TEST_UNREFERENCED_PARAMETER( error )

	( (vsmbr_test_bfio_values_t *) io_handle )->is_open = 1;

	return( 1 );
}

/* Closes a test file IO handle
 * Returns 0 if successful or -1 on error
 */
static int vsmbr_test_bfio_values_close(
           intptr_t *io_handle,
           libcerror_error_t **error )
{
	static char *function = "vsmbr_test_bfio_values_close";

	( (vsmbr_test_bfio_values_t *) io_handle )->is_open = 0;

	if( ( (vsmbr_test_bfio_values_t *) io_handle )->fail_close != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close.",
		 function );

		return( -1 );
	}
	return( 0 );
}

/* Reads from a test file IO handle
 * Returns the number of bytes read or -1 on error
 */
static ssize_t vsmbr_test_bfio_values_read(
               intptr_t *io_handle,
               uint8_t *buffer,
               size_t size,
               libcerror_error_t **error )
{
	vsmbr_test_bfio_values_t *values = NULL;
	static char *function            = "vsmbr_test_bfio_values_read";

	values = (vsmbr_test_bfio_values_t *) io_handle;

	if( (size64_t) values->offset >= (size64_t) values->data_size )
	{
		return( 0 );
	}
	if( size > ( values->data_size - (size_t) values->offset ) )
	{
		size = values->data_size - (size_t) values->offset;
	}
	if( memory_copy(
	     buffer,
	     &( values->data[ values->offset ] ),
	     size ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_COPY_FAILED,
		 "%s: unable to copy data.",
		 function );

		return( -1 );
	}
	values->offset += (off64_t) size;

	return( (ssize_t) size );
}

/* Seeks an offset in a test file IO handle, only SEEK_SET is supported
 * Returns the offset if successful or -1 on error
 */
static off64_t vsmbr_test_bfio_values_seek_offset(
               intptr_t *io_handle,
               off64_t offset,
               int whence,
               libcerror_error_t **error )
{
	static char *function = "vsmbr_test_bfio_values_seek_offset";

	if( ( whence != SEEK_SET )
	 || ( offset < 0 ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_SEEK_FAILED,
		 "%s: unable to seek offset.",
		 function );

		return( -1 );
	}
	( (vsmbr_test_bfio_values_t *) io_handle )->offset = offset;

	return( offset );
}

/* Determines if a test file IO handle is open
 * Returns 1 if open, 0 if not or -1 on error
 */
static int vsmbr_test_bfio_values_is_open(
           intptr_t *io_handle,
           libcerror_error_t **error )
{
	static char *function = "vsmbr_test_bfio_values_is_open";

	if( ( (vsmbr_test_bfio_values_t *) io_handle )->fail_is_open != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_GENERIC,
		 "%s: unable to determine if open.",
		 function );

		return( -1 );
	}
	return( ( (vsmbr_test_bfio_values_t *) io_handle )->is_open );
}

/* Retrieves the size of a test file IO handle
 * Returns 1 if successful or -1 on error
 */
static int vsmbr_test_bfio_values_get_size(
           intptr_t *io_handle,
           size64_t *size,
           libcerror_error_t **error VSMBR_TEST_ATTRIBUTE_UNUSED )
{
	VSMBR_TEST_UNREFERENCED_PARAMETER( error )

	*size = (size64_t) ( (vsmbr_test_bfio_values_t *) io_handle )->data_size;

	return( 1 );
}

/* Creates a test file IO handle of which functions can be made to fail
 * The handle is not opened
 * Returns 1 if successful or -1 on error
 */
int vsmbr_test_initialize_failing_file_io_handle(
     libbfio_handle_t **file_io_handle,
     vsmbr_test_bfio_values_t *values,
     libcerror_error_t **error )
{
	static char *function = "vsmbr_test_initialize_failing_file_io_handle";

	if( values == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid values.",
		 function );

		return( -1 );
	}
	if( libbfio_handle_initialize(
	     file_io_handle,
	     (intptr_t *) values,
	     &vsmbr_test_bfio_values_free,
	     NULL,
	     &vsmbr_test_bfio_values_open,
	     &vsmbr_test_bfio_values_close,
	     &vsmbr_test_bfio_values_read,
	     NULL,
	     &vsmbr_test_bfio_values_seek_offset,
	     NULL,
	     &vsmbr_test_bfio_values_is_open,
	     &vsmbr_test_bfio_values_get_size,
	     LIBBFIO_FLAG_IO_HANDLE_MANAGED,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to create file IO handle.",
		 function );

		return( -1 );
	}
	return( 1 );
}

/* Creates a synthetic MBR image file with primary and extended partitions
 * Returns 1 if successful or -1 on error
 */
int vsmbr_test_create_synthetic_mbr_file(
     const system_character_t *filename,
     libcerror_error_t **error )
{
	uint8_t *image_data   = NULL;
	FILE *file_stream     = NULL;
	static char *function = "vsmbr_test_create_synthetic_mbr_file";
	size_t image_size     = 32 * 512;
	size_t write_count    = 0;

	if( filename == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid filename.",
		 function );

		return( -1 );
	}
	image_data = (uint8_t *) memory_allocate(
	                          image_size );

	if( image_data == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_INSUFFICIENT,
		 "%s: unable to create image data.",
		 function );

		goto on_error;
	}
	if( memory_set(
	     image_data,
	     0,
	     image_size ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_SET_FAILED,
		 "%s: unable to clear image data.",
		 function );

		goto on_error;
	}
	/* Master Boot Record (sector 0)
	 * Disk identity: 0x11223344
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 440 ] ),
	 0x11223344UL );

	/* Primary partition 1: Linux (0x83), LBA 1, 8 sectors
	 */
	image_data[ 446 ] = 0x80;
	image_data[ 450 ] = 0x83;

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 454 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 458 ] ),
	 8 );

	/* Extended partition 2: Extended CHS (0x05), LBA 10, 22 sectors
	 */
	image_data[ 466 ] = 0x05;

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 470 ] ),
	 10 );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 474 ] ),
	 22 );

	image_data[ 510 ] = 0x55;
	image_data[ 511 ] = 0xaa;

	/* Extended Boot Record 1 (sector 10, offset 5120)
	 * Logical partition 1: NTFS (0x07), relative LBA 1, 4 sectors
	 */
	image_data[ 5120 + 450 ] = 0x07;

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 5120 + 454 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 5120 + 458 ] ),
	 4 );

	/* Next Extended Boot Record: Extended CHS (0x05), relative LBA 5 (sector 15), 17 sectors
	 */
	image_data[ 5120 + 466 ] = 0x05;

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 5120 + 470 ] ),
	 5 );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 5120 + 474 ] ),
	 17 );

	image_data[ 5120 + 510 ] = 0x55;
	image_data[ 5120 + 511 ] = 0xaa;

	/* Extended Boot Record 2 (sector 15, offset 7680)
	 * Logical partition 2: Linux (0x83), relative LBA 1, 16 sectors (8192 bytes)
	 */
	image_data[ 7680 + 450 ] = 0x83;

	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 7680 + 454 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( image_data[ 7680 + 458 ] ),
	 16 );

	image_data[ 7680 + 510 ] = 0x55;
	image_data[ 7680 + 511 ] = 0xaa;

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
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open file.",
		 function );

		goto on_error;
	}
	write_count = file_stream_write(
	               file_stream,
	               image_data,
	               image_size );

	if( file_stream_close(
	     file_stream ) != 0 )
	{
		file_stream = NULL;

		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close file.",
		 function );

		goto on_error;
	}
	file_stream = NULL;

	if( write_count != image_size )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_WRITE_FAILED,
		 "%s: unable to write image data.",
		 function );

		goto on_error;
	}
	memory_free(
	 image_data );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	if( image_data != NULL )
	{
		memory_free(
		 image_data );
	}
	return( -1 );
}

/* Removes a temporary test file
 */
void vsmbr_test_remove_file(
      const system_character_t *filename )
{
	if( filename == NULL )
	{
		return;
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	_wremove(
	 filename );
#else
	remove(
	 filename );
#endif
}

