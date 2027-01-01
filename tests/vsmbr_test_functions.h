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

#if !defined( _VSMBR_TEST_FUNCTIONS_H )
#define _VSMBR_TEST_FUNCTIONS_H

#include <common.h>
#include <types.h>

#include "vsmbr_test_libbfio.h"
#include "vsmbr_test_libcerror.h"

#if defined( __cplusplus )
extern "C" {
#endif

typedef struct vsmbr_test_bfio_values vsmbr_test_bfio_values_t;

/* The values of a test file IO handle of which functions can be made to fail
 */
struct vsmbr_test_bfio_values
{
	/* The data
	 */
	const uint8_t *data;

	/* The data size
	 */
	size_t data_size;

	/* The current offset
	 */
	off64_t offset;

	/* Value to indicate the handle is open
	 */
	int is_open;

	/* Value to indicate the is open function should fail
	 */
	int fail_is_open;

	/* Value to indicate the close function should fail
	 */
	int fail_close;

	/* Value to indicate the free function should fail
	 */
	int fail_free;
};

int vsmbr_test_get_narrow_source(
     const system_character_t *source,
     char *narrow_string,
     size_t narrow_string_size,
     libcerror_error_t **error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

int vsmbr_test_get_wide_source(
     const system_character_t *source,
     wchar_t *wide_string,
     size_t wide_string_size,
     libcerror_error_t **error );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

int vsmbr_test_open_file_io_handle(
     libbfio_handle_t **file_io_handle,
     uint8_t *data,
     size_t data_size,
     libcerror_error_t **error );

int vsmbr_test_close_file_io_handle(
     libbfio_handle_t **file_io_handle,
     libcerror_error_t **error );

int vsmbr_test_initialize_failing_file_io_handle(
     libbfio_handle_t **file_io_handle,
     vsmbr_test_bfio_values_t *values,
     libcerror_error_t **error );

int vsmbr_test_create_synthetic_mbr_file(
     const system_character_t *filename,
     libcerror_error_t **error );

void vsmbr_test_remove_file(
      const system_character_t *filename );

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _VSMBR_TEST_FUNCTIONS_H ) */

