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
 *      This file declares internal support interfaces for the
 *      strntoul library.
 *
 */

#ifndef STRNTOUL_DETAIL_HPP
#define STRNTOUL_DETAIL_HPP


#include <stddef.h>


namespace Detail
{

extern __attribute__((visibility("hidden"))) int          HandleBase(const char *&aString,
                                                                     const size_t &aLength,
                                                                     const int &aBase);
extern __attribute__((visibility("hidden"))) unsigned int GetDigit(const char &aCharacter);

}; // namespace Detail

#endif // STRNTOUL_DETAIL_HPP
