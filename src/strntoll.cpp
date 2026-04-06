/*
 *    Copyright (c) 2021 Grant Erickson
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
 *      This file implements a "missing" C99 interface for strntoll which
 *      adds a length parameter to the standard strtoll.
 *
 */


#include "strntoll.h"

#include <limits.h>

#include "strntoul-detail-signed-template.hpp"


/**
 *  @brief
 *    Convert a string to an long long integer.
 *
 *  This function is similar to the C99 standard strtoll, except that
 *  it will use at most @a aLength bytes from @a aString; and @a
 *  aString does @b not need to be null-terminated if it contains @a
 *  aLength or more bytes.
 *
 *  This attempts to convert the initial part of the string in @a
 *  aString to a long long integer value according to @a aBase, which must
 *  be between 2 and 36 inclusive, or be the special value 0 which
 *  implies that the base should be automatically-detected based on
 *  the content of @a aString.
 *
 *  The conversion continues up to @a aLength, a terminating null, or
 *  until an invalid character is encountered, whichever is less.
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
 *    The result of the conversion, unless the value would underflow
 *    or overflow. If an underflow occurs, this returns LLONG_MIN. If
 *    an overflow occurs, this returns LLONG_MAX. In both cases, errno
 *    is set to ERANGE.
 *
 *  @sa strtoll
 *  @sa strntoull
 *
 */
long long
strntoll(const char *aString, size_t aLength, char **aEnd, int aBase)
{
    return (Detail::StringExtentToSignedType<long long,
                                             unsigned long long,
                                             LLONG_MIN,
                                             LLONG_MAX,
                                             ULLONG_MAX>(aString, aLength, aEnd, aBase));
}
