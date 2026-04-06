#
#    Copyright 2024-2026 Grant Erickson. All Rights Reserved.
#
#    Licensed under the Apache License, Version 2.0 (the "License");
#    you may not use this file except in compliance with the License.
#    You may obtain a copy of the License at
#
#        http://www.apache.org/licenses/LICENSE-2.0
#
#    Unless required by applicable law or agreed to in writing, software
#    distributed under the License is distributed on an "AS IS" BASIS,
#    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
#    See the License for the specific language governing permissions and
#    limitations under the License.
#

##
#  @file
#    This file is the GNU automake template for the strntoul library.
#

include $(abs_top_nlbuild_autotools_dir)/automake/pre.am

lib_LTLIBRARIES                                                  = \
    libstrntoul.la                                                 \
    $(NULL)

SUBDIRS                                                          = \
    tests                                                          \
    $(NULL)

noinst_HEADERS                                                   = \
    strntoul-detail-signed-template.hpp                            \
    strntoul-detail-unsigned-template.hpp                          \
    strntoul-detail.hpp                                            \
    $(NULL)

# Public library headers to distribute and install.

include_HEADERS                                                  = \
    strntoimax.h                                                   \
    strntol.h                                                      \
    strntoll.h                                                     \
    strntoq.h                                                      \
    strntoul.h                                                     \
    strntoull.h                                                    \
    strntoumax.h                                                   \
    strntouq.h                                                     \
    $(NULL)

libstrntoul_la_LDFLAGS                                           = \
    -version_info $(LIBSTRNTOUL_VERSION_INFO)                      \
    $(NULL)

libstrntoul_la_CPPFLAGS                                          = \
    -D_BSD_SOURCE                                                  \
    -I$(top_srcdir)/src/include                                    \
    $(NULL)

libstrntoul_la_SOURCES                                           = \
    strntoimax.cpp                                                 \
    strntol.cpp                                                    \
    strntoll.cpp                                                   \
    strntoq.cpp                                                    \
    strntoul-detail.cpp                                            \
    strntoul.cpp                                                   \
    strntoull.cpp                                                  \
    strntoumax.cpp                                                 \
    strntouq.cpp                                                   \
    $(NULL)

install-headers: install-includeHEADERS

include $(abs_top_nlbuild_autotools_dir)/automake/post.am
