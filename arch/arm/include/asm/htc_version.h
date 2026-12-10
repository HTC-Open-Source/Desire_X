#ifndef __ASM_ARCH_MACH_MSM_HTC_VERSOIN_H
#define __ASM_ARCH_MACH_MSM_HTC_VERSOIN_H

#define HTC_PCBID_EVT_MIN   0   /* 0x00 */
#define HTC_PCBID_EVT_MAX   7   /* 0x07 */
#define HTC_PCBID_PVT_MIN   128 /* 0x80 */
#define HTC_PCBID_PVT_MAX   135 /* 0x87 */

#define BOARD_UNKNOWN   (-1)
#define BOARD_EVM       0

#define BOARD_CPEDUG_EVT_XA   1 /* 0x00 +1 */
#define BOARD_CPEDCG_EVT_XA   1 /* 0x00 +1 */
#define BOARD_CPEDTG_EVT_XA   1 /* 0x00 +1 */

#if 0
#define BOARD_EVT_XB    2       /* 0x01 +1 */
#define BOARD_EVT_XC    3       /* 0x02 +1 */
#define BOARD_EVT_XD    4       /* 0x03 +1 */
#define BOARD_EVT_XE    5       /* 0x04 +1 */
#define BOARD_EVT_XF    6       /* 0x05 +1 */
#define BOARD_EVT_XG    7       /* 0x06 +1 */
#define BOARD_EVT_XH    8       /* 0x07 +1 */

#define BOARD_PVT_A     128     /* 0x80 */
#define BOARD_PVT_B     129     /* 0x81 */
#define BOARD_PVT_C     130     /* 0x82 */
#define BOARD_PVT_D     131     /* 0x83 */
#define BOARD_PVT_E     132     /* 0x84 */
#define BOARD_PVT_F     133     /* 0x85 */
#define BOARD_PVT_G     134     /* 0x86 */
#define BOARD_PVT_H     135     /* 0x87 */
#endif

int htc_get_board_revision(void);

#endif

