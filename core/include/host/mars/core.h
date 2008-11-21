/*
 * Copyright 2008 Sony Corporation of America
 *
 *
 * Permission is hereby granted, free of charge, to any person obtaining
 * a copy of this Library and associated documentation files (the
 * "Library"), to deal in the Library without restriction, including
 * without limitation the rights to use, copy, modify, merge, publish,
 * distribute, sublicense, and/or sell copies of the Library, and to
 * permit persons to whom the Library is furnished to do so, subject to
 * the following conditions:
 *
 *  The above copyright notice and this permission notice shall be
 *  included in all copies or substantial portions of the Library.
 *
 *  If you modify the Library, you may copy and distribute your modified
 *  version of the Library in object code or as an executable provided
 *  that you also do one of the following:
 *
 *   Accompany the modified version of the Library with the complete
 *   corresponding machine-readable source code for the modified version
 *   of the Library; or,
 *
 *   Accompany the modified version of the Library with a written offer
 *   for a complete machine-readable copy of the corresponding source
 *   code of the modified version of the Library.
 *
 *
 * THE LIBRARY IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
 * EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
 * IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY
 * CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
 * TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE
 * LIBRARY OR THE USE OR OTHER DEALINGS IN THE LIBRARY.
 */

#ifndef MARS_CORE_H
#define MARS_CORE_H

/**
 * \file
 * \ingroup group_mars_core
 * \brief <b>[host]</b> MARS Core API
 */

#include <stddef.h>
#include <stdint.h>

#if defined(__cplusplus)
extern "C" {
#endif

/**
 * \ingroup group_mars_core
 * \brief <b>[host]</b> Allocates memory in host storage.
 *
 * \param[in] size		- size of memory block to allocate
 * \return
 *	void *			- pointer to allocated memory block
 */
void *mars_malloc(size_t size);

/**
 * \ingroup group_mars_core
 * \brief <b>[host]</b> Re-allocates memory in host storage.
 *
 * \param[in] ptr		- ptr to memory block to re-allocate
 * \param[in] size		- size of memory block to resize to
 * \return
 *	void *			- pointer to re-allocated memory block
 */
void *mars_realloc(void *ptr, size_t size);

/**
 * \ingroup group_mars_core
 * \brief <b>[host]</b> Frees memory allocated in host storage.
 *
 * \param[in] ptr		- ptr to memory block to free
 */
void mars_free(void *ptr);

/**
 * \ingroup group_mars_core
 * \brief <b>[host]</b> Allocates memory in shared storage accessible from MPU.
 *
 * \param[in] boundary		- memory address will be a multiple of boundary
 * \param[in] size		- size of memory block to allocate
 * \return
 *	void *			- pointer to allocated memory block
 */
void *mars_ea_memalign(size_t boundary, size_t size);

/**
 * \ingroup group_mars_core
 * \brief <b>[host]</b> Frees memory allocated in shared storage.
 *
 * \param[in] void *		- pointer to allocated memory block to free
 */
void mars_ea_free(void *ptr);

/**
 * \ingroup group_mars_core
 * \brief <b>[host]</b> Converts a 64-bit address to pointer.
 *
 * \param[in] ea		- 64-bit address
 * \return
 *	void *			- pointer value
 */
static inline void *mars_ea_to_ptr(uint64_t ea)
{
	return (void *)(uintptr_t)ea;
}

/**
 * \ingroup group_mars_core
 * \brief <b>[host]</b> Converts a pointer to 64-bit address.
 *
 * \param[in] ptr		- pointer value
 * \return
 *	uint64_t		- 64-bit address
 */
static inline uint64_t mars_ptr_to_ea(const void *ptr)
{
	return (uint64_t)(const uintptr_t)ptr;
}

/**
 * \ingroup group_mars_core
 * \brief <b>[host/MPU]</b> Returns tick counter value.
 *
 * \note Counter's frequency depends on runtime environment.
 *
 * \return
 *	uint32_t		- 32-bit tick counter value
 */
uint32_t mars_get_ticks(void);

#if defined(__cplusplus)
}
#endif

#endif
