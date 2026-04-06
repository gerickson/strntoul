/*
 *    Copyright (c) 2021-2026 Grant Erickson
 *    All rights reserved.
 *
 *    Licensed under the Apache License, Version 2.0 (the "License");
 *    you may not use this file except in compliance with the License.
 *    You may obtain a copy of the License at
 *
 *        http://www.apache.org/licenses/LICENSE-2.0
 *
 *    Unless required by applicable law or agreed to in writing,
 *    software distributed under the License is distributed on an "AS
 *    IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either
 *    express or implied.  See the License for the specific language
 *    governing permissions and limitations under the License.
 *
 */

/**
 *    @file
 *      This file implements a "missing" C99 interface for strntoull
 *      which adds a length parameter to the standard strtoull.
 *
 */

#include "strntoull.h"

#include <limits.h>

#include "strntoul-detail-unsigned-template.hpp"


/**
 *  @brief
 *    Convert a string to an unsigned long long integer.
 *
 *  This function is similar to the C99 standard strtoull, except that
 *  it will use at most @a aLength bytes from @a aString; and @a
 *  aString does @b not need to be null-terminated if it contains @a
 *  aLength or more bytes.
 *
 *  This attempts to convert the initial part of the string in @a
 *  aString to an unsigned long long integer value according to @a
 *  aBase, which must be between 2 and 36 inclusive, or be the special
 *  value 0 which implies that the base should be
 *  automatically-detected based on the content of @a aString.
 *
 *  @a aString may begin with an arbitrary amount of white space (as
 *  determined by isspace(3)) followed by a single optional '+' or '-'
 *  sign. If base is zero (0) or 16, the string may then include a
 *  "0x" or a "0X" prefix, and the number will be read in base 16
 *  (hexadecimal); otherwise, a zero (0) base is taken as ten (10)
 *  (decimal) unless the next character is '0', in which case it is
 *  taken as eight (8) (octal).
 *
 *  The conversion continues up to @a aLength, a terminating null, or
 *  until an invalid character is encountered for the base, whichever
 *  is less.
 *
 *  If @a aEnd is not null, this stores the address of the first
 *  invalid character in *@a aEnd. If there were no digits at all,
 *  this stores the original value of @a aString in *@a aEnd (and
 *  returns 0). In particular, if *@a aEnd is not null but **@a aEnd
 *  is '\0' or if @a aEnd - @a aString is equal to @a aLength on return,
 *  the entire string is valid and was fully converted.
 *
 *  On error, @a errno may be set as follows:
 *
 *    - EINVAL   @a aBase was an unsupported value.
 *    - ERANGE   The resulting conversion was out of range.
 *
 *  @param[in]   aString  A pointer to the string to convert.
 *  @param[in]   aLength  The maximum number of characters, in bytes,
 *                        of @a aString to process.
 *  @param[out]  aEnd     A pointer to storage for the first invalid
 *                        or the last valid character in @a aString.
 *  @param[in]   aBase    The base to use to interpret @a aString for
 *                        the conversion in the range 2 to 36,
 *                        inclusive.
 *
 *  @returns
 *    Either the result of the conversion or, if there was a leading
 *    minus sign, the negation of the result of the conversion
 *    represented as an unsigned value, unless the original
 *    (nonnegated) value would overflow; in the latter case, this
 *    returns ULLONG_MAX and sets @a errno to ERANGE.
 *
 *  @sa strtoull
 *  @sa strntoll
 *
 */
unsigned long long
strntoull(const char *aString, size_t aLength, char **aEnd, int aBase)
{
    return (Detail::StringExtentToUnsignedType<unsigned long long,
                                               ULLONG_MAX>(aString, aLength, aEnd, aBase));
}
