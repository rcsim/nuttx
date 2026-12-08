# ##############################################################################
# arch/renesas/src/common/CMakeLists.txt
#
# SPDX-License-Identifier: Apache-2.0
#
# Licensed to the Apache Software Foundation (ASF) under one or more contributor
# license agreements.  See the NOTICE file distributed with this work for
# additional information regarding copyright ownership.  The ASF licenses this
# file to you under the Apache License, Version 2.0 (the "License"); you may not
# use this file except in compliance with the License.  You may obtain a copy of
# the License at
#
# http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS, WITHOUT
# WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.  See the
# License for the specific language governing permissions and limitations under
# the License.
#
# ##############################################################################

# Only the RX parts have a CMake build so far (see the Make.defs of each chip
# for the others).

if(CONFIG_ARCH_RENESAS_RX)
  set(SRCS
      renesas_allocateheap.c
      renesas_createstack.c
      renesas_doirq.c
      renesas_exit.c
      renesas_getintstack.c
      renesas_initialize.c
      renesas_idle.c
      renesas_lowputs.c
      renesas_nputs.c
      renesas_releasestack.c
      renesas_switchcontext.c
      renesas_stackframe.c
      renesas_usestack.c)

  target_sources(arch PRIVATE ${SRCS})
endif()
