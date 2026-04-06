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
 *      This file implements internal support interfaces for the
 *      strntoul library.
 *
 */


#include "strntoul-detail.hpp"

#include <ctype.h>
#include <errno.h>
#include <limits.h>


namespace Detail
{

int
HandleBase(const char *&aString, const size_t &aLength, const int &aBase)
{
    int lRetval = 0;

    if (aLength > 0)
    {
        if (aBase == 0)
        {
            // If the caller indicated a base of zero (0), then we
            // automatically deduce the base from the content.

            if (*aString == '0')
            {
                // There is a leading zero (0). The content might be octal
                // or hexadecimal.

                aString++;

                // Determine if it is hexadecimal or should be assumed
                // octal.

                if ((aLength > 1) && ((*aString == 'x') || (*aString == 'X')))
                {
                    aString++;
                    lRetval = 16;
                }
                else
                {
                    // Back up so the leading '0' is available to the
                    // conversion loop as a valid octal (or decimal) digit.

                    aString--;
                    lRetval = 8;
                }
            }
            else
            {
                lRetval = 10;
            }
        }
        else if (aBase == 16)
        {
            lRetval = aBase;

            // If the caller indicated the content is hexadecimal, then
            // skip any leading '0[xX]', if present.

            if (((aLength > 0) && (aString[0] == '0')) &&
                ((aLength > 1) && ((aString[1] == 'x') || aString[1] == 'X')))
            {
                aString += 2;
            }
        }
        else if ((aBase >=2) && (aBase <= 36))
        {
            lRetval = aBase;
        }
        else
        {
            lRetval = -EINVAL;
        }
    }

    return (lRetval);
}

unsigned int
GetDigit(const char &aCharacter)
{
    unsigned int lRetval;

    if (isdigit(aCharacter))
    {
        lRetval = static_cast<unsigned int>(aCharacter - '0');
    }
    else if (isalpha(aCharacter))
    {
        if (isupper(aCharacter))
            lRetval = static_cast<unsigned int>((aCharacter - 'A') + 10);
        else if (islower(aCharacter))
            lRetval = static_cast<unsigned int>((aCharacter - 'a') + 10);
        else
            lRetval = INT_MAX;
    }
    else
    {
        lRetval = INT_MAX;
    }

    return (lRetval);
}

}; // namespace Detail
