/*
 *    Copyright (c) 2026 Grant Erickson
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
 *      This file defines a "missing" C11 / POSIX.1-2008 interface for
 *      strntoumax which adds a length parameter to the standard
 *      strtoumax.
 *
 */

#ifndef STRNTOUMAX_H
#define STRNTOUMAX_H

#include <inttypes.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

extern uintmax_t strntoumax(const char *aString, size_t aLength, char **aEnd, int aBase);

#ifdef __cplusplus
}
#endif

#endif /* STRNTOUMAX_H */
