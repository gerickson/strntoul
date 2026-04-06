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
 *      This file defines a type-parameterized template for converting
 *      a length-delimited string to an unsigned integer value.
 *
 */
 
#ifndef STRNTOUL_DETAIL_UNSIGNED_TEMPLATE_HPP
#define STRNTOUL_DETAIL_UNSIGNED_TEMPLATE_HPP


#include <ctype.h>
#include <errno.h>
#include <stddef.h>

#include "strntoul-detail.hpp"


namespace Detail
{

template <typename     UnsignedType,
          UnsignedType MaximumValue>
UnsignedType
StringExtentToUnsignedType(const char *aString, const size_t &aLength, char **aEnd, const int &aBase)
{
    const char *  p               = aString;
    bool          isNegative      = false;
    bool          wouldOverflow   = false;
    bool          convertedDigits = false;
    int           lBase;
    UnsignedType lRetval = 0;

    if (aLength == 0)
    {
        goto done;
    }

    // Skip any leading space and determine the sign, if any.

    while ((p < (aString + aLength)) && isspace(*p))
    {
        p++;
    }

    if (p < (aString + aLength))
    {
        if (*p == '-')
        {
            isNegative = true;
            p++;
        }
        else if (*p == '+')
        {
            p++;
        }
    }

    // Handle computing and sanity-checking the base.

    lBase = Detail::HandleBase(p, aLength - static_cast<size_t>(p - aString), aBase);
    if (lBase < 0)
    {
        errno   = -lBase;
        lRetval = 0;

        goto done;
    }

    // Begin the conversion, based on the base and the available
    // characters to convert.
    //
    // Special case a few, common power-of-two cases in which the
    // shifts are substantially more efficient than the divides and
    // multiplies required for the shift-and-accumulate conversion
    // algorithm.

    if ((lBase == 2) || (lBase == 8) || (lBase == 16))
    {
        const unsigned     kShift            = ((lBase  == 2) ? 1 :
                                                ((lBase == 8) ? 3 : 4));
        const UnsignedType lOverflowSentinel = MaximumValue >> kShift;

        while (p < (aString + aLength))
        {
            const unsigned int lDigit = Detail::GetDigit(*p);

            if (lDigit >= static_cast<unsigned int>(lBase))
                break;

            // Check-and-shift, checking first if the shift would
            // cause an overflow.

            if (lRetval > lOverflowSentinel)
            {
                wouldOverflow = true;
            }

            lRetval <<= kShift;

            // Check-and-accumulate, checking first if the accumulate
            // would cause an overflow.

            if (lDigit > (MaximumValue - lRetval))
            {
                wouldOverflow = true;
            }

            lRetval += lDigit;

            convertedDigits = true;

            p++;
        }
    }
    else if ((lBase >= 2) && (lBase <= 36))
    {
        const UnsignedType lOverflowSentinel = MaximumValue / static_cast<unsigned int>(lBase);

        while (p < (aString + aLength))
        {
            const unsigned int lDigit = Detail::GetDigit(*p);

            if (lDigit >= static_cast<unsigned int>(lBase))
                break;

            // Check-and-shift, checking first if the shift would
            // cause an overflow.

            if (lRetval > lOverflowSentinel)
            {
                wouldOverflow = true;
            }

            lRetval *= static_cast<unsigned int>(lBase);

            // Check-and-accumulate, checking first if the accumulate
            // would cause an overflow.

            if (lDigit > (MaximumValue - lRetval))
            {
                wouldOverflow = true;
            }

            lRetval += lDigit;

            convertedDigits = true;

            p++;
        }
    }

 done:
    // If no digits were converted, then the standard says that aEnd,
    // if non-null, must be equal to aString.

    if (!convertedDigits)
    {
        p = aString;
    }

    if (aEnd != nullptr)
    {
        *aEnd = const_cast<char *>(p);
    }

    if (wouldOverflow) {
        errno   = ERANGE;
        lRetval = MaximumValue;
    }

    if (isNegative) {
        lRetval = -lRetval;
    }

    return (lRetval);
}

}; // namespace Detail

#endif // STRNTOUL_DETAIL_UNSIGNED_TEMPLATE_HPP