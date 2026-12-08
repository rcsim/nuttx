# ##############################################################################
# arch/renesas/src/rx/CMakeLists.txt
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

# Code shared by the RX cores (RXv2/RXv3), as in rx/Make.defs

set(SRCS rx_head.S rx_vector.S rx_copystate.c rx_exception.c rx_initialstate.c
         rx_registerdump.c)

if(CONFIG_ENABLE_ALL_SIGNALS)
  list(APPEND SRCS rx_schedulesigaction.c rx_sigdeliver.c)
endif()

target_sources(arch PRIVATE ${SRCS})
