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
 *      a length-delimited string to a signed integer value by
 *      wrapping the corresponding unsigned conversion template.
 *
 */

#ifndef STRNTOUL_DETAIL_SIGNED_TEMPLATE_HPP
#define STRNTOUL_DETAIL_SIGNED_TEMPLATE_HPP


#include <ctype.h>
#include <errno.h>
#include <stddef.h>

#include "strntoul-detail-unsigned-template.hpp"


namespace Detail
{

template <typename     SignedType,
          typename     UnsignedType,
          SignedType   SignedMinimumValue,
          SignedType   SignedMaximumValue,
          UnsignedType UnsignedMaximumValue>
SignedType
StringExtentToSignedType(const char *aString, const size_t &aLength, char **aEnd, const int &aBase)
{
    const char * p                                = aString;
    bool         calledStringExtentToUnsignedType = false;
    bool         isNegative                       = false;
    SignedType   lRetval                          = 0;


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
        UnsignedType lResult;

        if (*p == '-')
        {
            isNegative = true;

            p++;

            lResult = Detail::StringExtentToUnsignedType<UnsignedType, UnsignedMaximumValue>(p,
                                                                                             aLength - static_cast<size_t>(p - aString),
                                                                                             aEnd,
                                                                                             aBase);
            lRetval = static_cast<SignedType>(-lResult);
        }
        else
        {
            if (*p == '+')
            {
                p++;
            }

            lResult = Detail::StringExtentToUnsignedType<UnsignedType, UnsignedMaximumValue>(p,
                                                                                             aLength - static_cast<size_t>(p - aString),
                                                                                             aEnd,
                                                                                             aBase);
            lRetval = static_cast<SignedType>(lResult);
        }

        calledStringExtentToUnsignedType = true;
    
        // Check whether the successfully-converted unsigned result
        // exceeds the representable range of the signed type.
    
        if (errno != ERANGE)
        {
            const UnsignedType kNegLimit = static_cast<UnsignedType>(SignedMaximumValue) + 1;

            if (isNegative ? (lResult > kNegLimit) : (lResult > static_cast<UnsignedType>(SignedMaximumValue)))
            {
                errno = ERANGE;
            }
        }    
    }

 done:
    // If no digits were converted, then the standard says that aEnd,
    // if non-null, must be equal to aString.

    if ((lRetval == 0) && ((aEnd != nullptr) && (!calledStringExtentToUnsignedType || (p == *aEnd))))
    {
        *aEnd = const_cast<char *>(aString);
    }

    // If the correct value is outside the range of representable values, the
    // standards says 'SignedMinimumValue' or 'SignedMaximumValue' shall be
    // returned (according to the sign of the value), and errno set to ERANGE
    // (which was set from 'StringExtentToUnsignedType').

    if (errno == ERANGE)
    {
        lRetval = (isNegative) ? SignedMinimumValue : SignedMaximumValue;
    }

    return (lRetval);
}

}; // namespace Detail

#endif // STRNTOUL_DETAIL_SIGNED_TEMPLATE_HPP
