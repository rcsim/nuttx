# ##############################################################################
# arch/renesas/src/CMakeLists.txt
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

add_subdirectory(${NUTTX_CHIP_ABS_DIR} exclude_chip EXCLUDE_FROM_ALL)
add_subdirectory(common)

set(ARCH_INCLUDES ${NUTTX_CHIP_ABS_DIR} common)

# The RX core code shared by the RX cores.  A chip joins through its core
# symbol, as its Make.defs does by including rx/Make.defs.

if(CONFIG_ARCH_RX_V3)
  add_subdirectory(rx)
  list(APPEND ARCH_INCLUDES rx)
endif()

target_include_directories(arch BEFORE PUBLIC ${ARCH_INCLUDES})
