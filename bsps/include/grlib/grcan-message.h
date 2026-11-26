/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup RTEMSDeviceGRCANMessage
 *
 * @brief This header file defines the GRCAN and GRCANFD message descriptor
 *   interface.
 */

/*
 * Copyright (C) 2026 embedded brains GmbH & Co. KG
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

/*
 * The spec:/... comments allow you to identify content which is
 * duplicated in the rtems and rtems-docs repositories.
 */

/* Find related documentation with spec:/dev/grlib/if/grcan-message-header */

#ifndef _GRLIB_GRCAN_MESSAGE_H
#define _GRLIB_GRCAN_MESSAGE_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Find related documentation with spec:/dev/grlib/if/grcan-message */

/**
 * @defgroup RTEMSDeviceGRCANMessage GRCAN Message
 *
 * @ingroup RTEMSDeviceGRLIB
 *
 * @brief This group contains the GRCAN Message interfaces.
 *
 * @{
 */

/**
 * @defgroup RTEMSDeviceGRCANMessageFLAGS0 Message Identifier Word (FLAGS_0)
 *
 * @brief This group contains register bit definitions.
 *
 * @{
 */

#define GRCAN_MSG_FLAGS_0_ID_SHIFT 0
#define GRCAN_MSG_FLAGS_0_ID_MASK  0x1fffffffU
#define GRCAN_MSG_FLAGS_0_ID_GET( _reg ) \
  ( ( ( _reg ) & GRCAN_MSG_FLAGS_0_ID_MASK ) >> GRCAN_MSG_FLAGS_0_ID_SHIFT )
#define GRCAN_MSG_FLAGS_0_ID_SET( _reg, _val )     \
  ( ( ( _reg ) & ~GRCAN_MSG_FLAGS_0_ID_MASK ) |    \
    ( ( ( _val ) << GRCAN_MSG_FLAGS_0_ID_SHIFT ) & \
      GRCAN_MSG_FLAGS_0_ID_MASK ) )
#define GRCAN_MSG_FLAGS_0_ID( _val ) \
  ( ( ( _val ) << GRCAN_MSG_FLAGS_0_ID_SHIFT ) & GRCAN_MSG_FLAGS_0_ID_MASK )

#define GRCAN_MSG_FLAGS_0_RTR 0x40000000U

#define GRCAN_MSG_FLAGS_0_IDE 0x80000000U

/** @} */

/**
 * @defgroup RTEMSDeviceGRCANMessageFLAGS1 \
 *   Message Status and Length Word (FLAGS_1)
 *
 * @brief This group contains register bit definitions.
 *
 * @{
 */

#define GRCAN_MSG_FLAGS_1_ERRPASS 0x1U

#define GRCAN_MSG_FLAGS_1_BUSOFF 0x2U

#define GRCAN_MSG_FLAGS_1_OR 0x4U

#define GRCAN_MSG_FLAGS_1_BMERR 0x8U

#define GRCAN_MSG_FLAGS_1_RXERRCNTR_SHIFT 8
#define GRCAN_MSG_FLAGS_1_RXERRCNTR_MASK  0xff00U
#define GRCAN_MSG_FLAGS_1_RXERRCNTR_GET( _reg )        \
  ( ( ( _reg ) & GRCAN_MSG_FLAGS_1_RXERRCNTR_MASK ) >> \
    GRCAN_MSG_FLAGS_1_RXERRCNTR_SHIFT )
#define GRCAN_MSG_FLAGS_1_RXERRCNTR_SET( _reg, _val )     \
  ( ( ( _reg ) & ~GRCAN_MSG_FLAGS_1_RXERRCNTR_MASK ) |    \
    ( ( ( _val ) << GRCAN_MSG_FLAGS_1_RXERRCNTR_SHIFT ) & \
      GRCAN_MSG_FLAGS_1_RXERRCNTR_MASK ) )
#define GRCAN_MSG_FLAGS_1_RXERRCNTR( _val )             \
  ( ( ( _val ) << GRCAN_MSG_FLAGS_1_RXERRCNTR_SHIFT ) & \
    GRCAN_MSG_FLAGS_1_RXERRCNTR_MASK )

#define GRCAN_MSG_FLAGS_1_TXERRCNTR_SHIFT 16
#define GRCAN_MSG_FLAGS_1_TXERRCNTR_MASK  0xff0000U
#define GRCAN_MSG_FLAGS_1_TXERRCNTR_GET( _reg )        \
  ( ( ( _reg ) & GRCAN_MSG_FLAGS_1_TXERRCNTR_MASK ) >> \
    GRCAN_MSG_FLAGS_1_TXERRCNTR_SHIFT )
#define GRCAN_MSG_FLAGS_1_TXERRCNTR_SET( _reg, _val )     \
  ( ( ( _reg ) & ~GRCAN_MSG_FLAGS_1_TXERRCNTR_MASK ) |    \
    ( ( ( _val ) << GRCAN_MSG_FLAGS_1_TXERRCNTR_SHIFT ) & \
      GRCAN_MSG_FLAGS_1_TXERRCNTR_MASK ) )
#define GRCAN_MSG_FLAGS_1_TXERRCNTR( _val )             \
  ( ( ( _val ) << GRCAN_MSG_FLAGS_1_TXERRCNTR_SHIFT ) & \
    GRCAN_MSG_FLAGS_1_TXERRCNTR_MASK )

#define GRCAN_MSG_FLAGS_1_BRS 0x2000000U

#define GRCAN_MSG_FLAGS_1_FDF 0x4000000U

#define GRCAN_MSG_FLAGS_1_DLC_SHIFT 28
#define GRCAN_MSG_FLAGS_1_DLC_MASK  0xf0000000U
#define GRCAN_MSG_FLAGS_1_DLC_GET( _reg ) \
  ( ( ( _reg ) & GRCAN_MSG_FLAGS_1_DLC_MASK ) >> GRCAN_MSG_FLAGS_1_DLC_SHIFT )
#define GRCAN_MSG_FLAGS_1_DLC_SET( _reg, _val )     \
  ( ( ( _reg ) & ~GRCAN_MSG_FLAGS_1_DLC_MASK ) |    \
    ( ( ( _val ) << GRCAN_MSG_FLAGS_1_DLC_SHIFT ) & \
      GRCAN_MSG_FLAGS_1_DLC_MASK ) )
#define GRCAN_MSG_FLAGS_1_DLC( _val ) \
  ( ( ( _val ) << GRCAN_MSG_FLAGS_1_DLC_SHIFT ) & GRCAN_MSG_FLAGS_1_DLC_MASK )
#define GRCAN_MSG_FLAGS_1_DLC_BYTES_0  0U
#define GRCAN_MSG_FLAGS_1_DLC_BYTES_1  1U
#define GRCAN_MSG_FLAGS_1_DLC_BYTES_2  2U
#define GRCAN_MSG_FLAGS_1_DLC_BYTES_3  3U
#define GRCAN_MSG_FLAGS_1_DLC_BYTES_4  4U
#define GRCAN_MSG_FLAGS_1_DLC_BYTES_5  5U
#define GRCAN_MSG_FLAGS_1_DLC_BYTES_6  6U
#define GRCAN_MSG_FLAGS_1_DLC_BYTES_7  7U
#define GRCAN_MSG_FLAGS_1_DLC_BYTES_8  8U
#define GRCAN_MSG_FLAGS_1_DLC_BYTES_12 9U
#define GRCAN_MSG_FLAGS_1_DLC_BYTES_16 10U
#define GRCAN_MSG_FLAGS_1_DLC_BYTES_20 11U
#define GRCAN_MSG_FLAGS_1_DLC_BYTES_24 12U
#define GRCAN_MSG_FLAGS_1_DLC_BYTES_32 13U
#define GRCAN_MSG_FLAGS_1_DLC_BYTES_48 14U
#define GRCAN_MSG_FLAGS_1_DLC_BYTES_64 15U

/** @} */

/**
 * @defgroup RTEMSDeviceGRCANMessageDATA0123 \
 *   Message Data Word for Byte 0 to Byte 3 (DATA_0_1_2_3)
 *
 * @brief This group contains register bit definitions.
 *
 * @{
 */

#define GRCAN_MSG_DATA_0_1_2_3_DATA_SHIFT 0
#define GRCAN_MSG_DATA_0_1_2_3_DATA_MASK  0xffffffffU
#define GRCAN_MSG_DATA_0_1_2_3_DATA_GET( _reg )        \
  ( ( ( _reg ) & GRCAN_MSG_DATA_0_1_2_3_DATA_MASK ) >> \
    GRCAN_MSG_DATA_0_1_2_3_DATA_SHIFT )
#define GRCAN_MSG_DATA_0_1_2_3_DATA_SET( _reg, _val )     \
  ( ( ( _reg ) & ~GRCAN_MSG_DATA_0_1_2_3_DATA_MASK ) |    \
    ( ( ( _val ) << GRCAN_MSG_DATA_0_1_2_3_DATA_SHIFT ) & \
      GRCAN_MSG_DATA_0_1_2_3_DATA_MASK ) )
#define GRCAN_MSG_DATA_0_1_2_3_DATA( _val )             \
  ( ( ( _val ) << GRCAN_MSG_DATA_0_1_2_3_DATA_SHIFT ) & \
    GRCAN_MSG_DATA_0_1_2_3_DATA_MASK )

/** @} */

/**
 * @defgroup RTEMSDeviceGRCANMessageDATA4567 \
 *   Message Data Word for Byte 4 to Byte 7 (DATA_4_5_6_7)
 *
 * @brief This group contains register bit definitions.
 *
 * @{
 */

#define GRCAN_MSG_DATA_4_5_6_7_DATA_SHIFT 0
#define GRCAN_MSG_DATA_4_5_6_7_DATA_MASK  0xffffffffU
#define GRCAN_MSG_DATA_4_5_6_7_DATA_GET( _reg )        \
  ( ( ( _reg ) & GRCAN_MSG_DATA_4_5_6_7_DATA_MASK ) >> \
    GRCAN_MSG_DATA_4_5_6_7_DATA_SHIFT )
#define GRCAN_MSG_DATA_4_5_6_7_DATA_SET( _reg, _val )     \
  ( ( ( _reg ) & ~GRCAN_MSG_DATA_4_5_6_7_DATA_MASK ) |    \
    ( ( ( _val ) << GRCAN_MSG_DATA_4_5_6_7_DATA_SHIFT ) & \
      GRCAN_MSG_DATA_4_5_6_7_DATA_MASK ) )
#define GRCAN_MSG_DATA_4_5_6_7_DATA( _val )             \
  ( ( ( _val ) << GRCAN_MSG_DATA_4_5_6_7_DATA_SHIFT ) & \
    GRCAN_MSG_DATA_4_5_6_7_DATA_MASK )

/** @} */

/**
 * @brief This structure defines the GRCAN Message descriptor memory map.
 *
 * The GRCAN and the GRCANFD use this layout for a message descriptor. The
 * GRCAN reserves bit 25 and bit 26 of the FLAGS_1 word, so the BRS and FDF
 * fields apply to the GRCANFD only. For the GRCAN, a DLC value above 8 is
 * illegal, see table 628 on page 581.
 */
typedef struct grcan_message {
  /**
   * @brief See @ref RTEMSDeviceGRCANMessageFLAGS0.
   */
  uint32_t flags_0;

  /**
   * @brief See @ref RTEMSDeviceGRCANMessageFLAGS1.
   */
  uint32_t flags_1;

  /**
   * @brief See @ref RTEMSDeviceGRCANMessageDATA0123.
   */
  uint32_t data_0_1_2_3;

  /**
   * @brief See @ref RTEMSDeviceGRCANMessageDATA4567.
   */
  uint32_t data_4_5_6_7;
} grcan_message;

/** @} */

#ifdef __cplusplus
}
#endif

#endif /* _GRLIB_GRCAN_MESSAGE_H */
