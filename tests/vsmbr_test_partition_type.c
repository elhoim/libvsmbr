/*
 * Library partition_type type test program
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
#include <narrow_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vsmbr_test_libcerror.h"
#include "vsmbr_test_libvsmbr.h"
#include "vsmbr_test_macros.h"
#include "vsmbr_test_memory.h"
#include "vsmbr_test_unused.h"

#include "../libvsmbr/libvsmbr_partition_type.h"

#if defined( __GNUC__ ) && !defined( LIBVSMBR_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )

/* Tests the libvsmbr_partition_type_get_description function
 * Returns 1 if successful or 0 if not
 */
int vsmbr_test_partition_type_get_description(
     void )
{
	const char *description = NULL;
	int result              = 0;

	/* Test regular cases
	 */
	description = libvsmbr_partition_type_get_description(
	               0x00 );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	result = narrow_string_compare(
	          description,
	          "Empty",
	          6 );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = libvsmbr_partition_type_get_description(
	               0x83 );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	result = narrow_string_compare(
	          description,
	          "Linux",
	          6 );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = libvsmbr_partition_type_get_description(
	               0x0d );

	VSMBR_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	result = narrow_string_compare(
	          description,
	          "Unknown",
	          8 );

	VSMBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( HAVE_DEBUG_OUTPUT ) */
#endif /* defined( __GNUC__ ) && !defined( LIBVSMBR_DLL_IMPORT ) */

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

#if defined( __GNUC__ ) && !defined( LIBVSMBR_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )

	VSMBR_TEST_RUN(
	 "libvsmbr_partition_type_get_description",
	 vsmbr_test_partition_type_get_description );

#endif
#endif

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBVSMBR_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )

on_error:
	return( EXIT_FAILURE );

#endif
#endif
}

