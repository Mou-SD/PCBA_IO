#ifndef __rkspi_H
#define __rkspi_H

#ifdef __cplusplus
extern "C" {
#endif

#include "../core/base.h"
#include <semaphore.h>

#pragma pack(1)     //设置编译器1字节对齐，防止结构体大小和成员内存地址改变
typedef struct transfer
{
	uint8	zero;				//没有使用
	int32	force[4];			//力传感器 1ms给了4个数据   [0]是最新的数据
	int32	motion[4];			//位移数据 1ms给了4个数据   [0]是最新的数据
	uint16	Io_In;				//Io -IN
	uint16	Io_Out;				//Io -Out
	uint8	crc;				//校验
} Transfer;

struct rockchip_spi {
	uint32 ctrlr0;
	uint32 ctrlr1;
	uint32 enr;
	uint32 ser;
	uint32 baudr;
	uint32 txftlr;
	uint32 rxftlr;
	uint32 txflr;
	uint32 rxflr;
	uint32 sr;
	uint32 ipr;
	uint32 imr;
	uint32 isr;
	uint32 risr;
	uint32 icr;
	uint32 dmacr;
	uint32 dmatdlr;
	uint32 dmardlr;		/* 0x44 */
	uint32 ver;
	uint32 reserved[0xee];
	uint32 txdr[0x100];	/* 0x400 */
	uint32 rxdr[0x100];	/* 0x800 */
};


/* CTRLR0 */
enum {
	DFS_SHIFT = 0,	/* Data Frame Size */
	DFS_MASK = 3,
	DFS_4BIT = 0,
	DFS_8BIT,
	DFS_16BIT,
	DFS_RESV,

	CFS_SHIFT = 2,	/* Control Frame Size */
	CFS_MASK = 0xf,

	SCPH_SHIFT = 6,	/* Serial Clock Phase */
	SCPH_MASK = 1,
	SCPH_TOGMID = 0,	/* SCLK toggles in middle of first data bit */
	SCPH_TOGSTA,		/* SCLK toggles at start of first data bit */

	SCOL_SHIFT = 7,	/* Serial Clock Polarity */
	SCOL_MASK = 1,
	SCOL_LOW = 0,	/* Inactive state of serial clock is low */
	SCOL_HIGH,		/* Inactive state of serial clock is high */

	CSM_SHIFT = 8,	/* Chip Select Mode */
	CSM_MASK = 0x3,
	CSM_KEEP = 0,	/* ss_n stays low after each frame  */
	CSM_HALF,		/* ss_n high for half sclk_out cycles */
	CSM_ONE,		/* ss_n high for one sclk_out cycle */
	CSM_RESV,

	SSN_DELAY_SHIFT = 10,	/* SSN to Sclk_out delay */
	SSN_DELAY_MASK = 1,
	SSN_DELAY_HALF = 0,	/* 1/2 sclk_out cycle */
	SSN_DELAY_ONE = 1,	/* 1 sclk_out cycle */

	SEM_SHIFT = 11,	/* Serial Endian Mode */
	SEM_MASK = 1,
	SEM_LITTLE = 0,	/* little endian */
	SEM_BIG,		/* big endian */

	FBM_SHIFT = 12,	/* First Bit Mode */
	FBM_MASK = 1,
	FBM_MSB = 0,	/* first bit is MSB */
	FBM_LSB,		/* first bit in LSB */

	HALF_WORD_TX_SHIFT = 13,	/* Byte and Halfword Transform */
	HALF_WORD_MASK = 1,
	HALF_WORD_ON = 0,	/* apb 16bit write/read, spi 8bit write/read */
	HALF_WORD_OFF,		/* apb 8bit write/read, spi 8bit write/read */

	RXDSD_SHIFT = 14,	/* Rxd Sample Delay, in cycles */
	RXDSD_MASK = 3,

	FRF_SHIFT = 16,	/* Frame Format */
	FRF_MASK = 3,
	FRF_SPI = 0,	/* Motorola SPI */
	FRF_SSP,			/* Texas Instruments SSP*/
	FRF_MICROWIRE,		/* National Semiconductors Microwire */
	FRF_RESV,

	TMOD_SHIFT = 18,	/* Transfer Mode */
	TMOD_MASK = 3,
	TMOD_TR = 0,	/* xmit & recv */
	TMOD_TO,		/* xmit only */
	TMOD_RO,		/* recv only */
	TMOD_RESV,

	OMOD_SHIFT = 20,	/* Operation Mode */
	OMOD_MASK = 1,
	OMOD_MASTER = 0,	/* Master Mode */
	OMOD_SLAVE,		/* Slave Mode */
};

/* SR */
enum {
	SR_MASK = 0x7f,
	SR_BUSY = 1 << 0,
	SR_TF_FULL = 1 << 1,
	SR_TF_EMPT = 1 << 2,
	SR_RF_EMPT = 1 << 3,
	SR_RF_FULL = 1 << 4,
};

struct rockchip_spi_priv 
{
	struct rockchip_spi* regs;
	unsigned int mode;
	uint8 bits_per_word;		/* max 16 bits per word */
	uint8 n_bytes;
	unsigned int clock_div;
	uint cr0;
	uint32 rsd;			/* Rx sample delay cycles */
	uint32 fifo_len;
	uint32 fifo_rx_th;			/* wait for rx thethold then read fifo */
	sem_t* lock;			/* Lock for thread */
};

#pragma pack()

//extern "C"

//extern Transfer		SpiSend_frame, SpiRecv_frame;
//extern TimeData		SpiTimeData;

extern int		SpiDataUpdate_crc();
extern int      SpiDataUpdate_out_test();
extern int      SpiDataUpdate_in_test();
extern int      SpiDataUpdate_sensor_test();

extern void		SpiInit();
extern bool		bSpiConnected;
extern uint64_t crc_err_cnt;
extern uint16 IO_OUT_VALUE;

extern void SPI1_TEST();
extern void SPI1_STOP();
extern void IO_CRC_TEST();
extern void IO_OUT_IN_TEST();
extern void I0_IN_TEST();
extern void IO_SENSOR_TEST();

#ifdef __cplusplus
}
#endif

#endif

