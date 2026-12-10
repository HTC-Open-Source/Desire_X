#ifndef CPLD_H
#define CPLD_H

/* 
 * CPLD programming interface
 * 
 * - I/O blocking function:
 *   cpld_gpio_read / cpld_gpio_write
 */
#include <linux/irqreturn.h>

/* GPIOs in ACPU for CPLD */
#define GPIO_CPLD_RST       (49)
#define GPIO_CPLD_CLK       (4)
#define GPIO_CPLD_INT       (39)
#define GPIO_CPLD_I2CEN     (116)


/* CPLD regiser definition */
#define CPLD_REG_1 0x70
#define CPLD_REG_2 0x61
#define CPLD_REG_3 0x52
#define CPLD_REG_4 0x43
#define CPLD_REG_5 0x3C
#define CPLD_REG_6 0x25
#define CPLD_REG_7 0x16
#define CPLD_REG_8 0x07
#define CPLD_REG_INTR_STATUS CPLD_REG_8
#define CPLD_REG_INTR_MASK CPLD_REG_6


/* CP3 CPLD programmer guide - v01 
 * Reg1	0x70	0xE0	0xE1	R/W	Control CPLD GPO 1~8
 * Reg2	0x61	0xC2	0xC3	R/W	Control CPLD GPO 9~16
 * Reg3	0x52	0xA4	0xA5	R/W	Control CPLD GPO 17~24
 * Reg4	0x43	0x86	0x87	R/W	Control CPLD GPO 25~32
 * Reg5	0x34	0x68	0x69	R/W	Control CPLD GPO 33~40
 */

/*
 * CPLD_IRQ_VOL_UP - irq number of volume-up key
 * CPLD_IRQ_VOL_DW - irq number of volume-down key
 * CPLD_IRQ_HP - irq number of head phone
 * CPLD_IRQ_USB_ID - irq number of USB ID 
 * CPLD_IRQ_CHARGE_STATE - irq number of charger state
 * CPLD_IRQ_CHARGE_INT - irq number of charger interrupt
 */
enum cpld_irq {
	CPLD_IRQ_USB_ID = 0,
	CPLD_IRQ_CHARGE_INT,
	CPLD_IRQ_CHARGE_STATE,
	CPLD_IRQ_VOL_UP,
	CPLD_IRQ_VOL_DW,
	CPLD_IRQ_HP,
	/* define  more IRQs here.*/
	CPLD_IRQ_NUM,
};

typedef enum cpld_irq cpld_irq_t;
typedef void (*cpld_irq_handler_t)(unsigned long);

/* cpld_request_irq - request irq from CPLD device
 * @cpld_irq_num: interrupt number
 * @handler: interrupt handler
 * @dev: parameter for interrupt hander
 * @return:
 * 0  - normal
 * -1 - error - shared irq isn't allowed.
 */
int
cpld_request_irq(const cpld_irq_t cpld_irq_num, cpld_irq_handler_t handler, void *dev);

int 
cpld_release_irq(enum cpld_irq irq_from_CPLD);


/* cpld_irq_mask - mask interrupt of cpld_irq 
 * @return:
 *  0 - normal
 * -1 - error
 *
 * In default this function is invoked by key driver to mask wake-up source interrupt.
 */
int cpld_irq_mask(cpld_irq_t cpld_irq_num);
int cpld_irq_unmask(cpld_irq_t cpld_irq_num);

typedef enum {
       CPLD_GPIO_IN = 0,
       CPLD_GPIO_OUT =1,
}cpld_dir_t;

/*
 *  CPLD Extern GPIO, MASK, STATUS
 */
typedef enum {
/*
 *  (GPO 1 ~ 8)
 */
        CPLD_EXT_GPIO_LCMIO_1V8_EN = 1,         //Output level of LCMIO_1V8_EN
        CPLD_EXT_GPIO_LCM_3V_EN,                //Output level of LCM_3V_EN
        CPLD_EXT_GPIO_LCD_RST,                  //Output level of LCD_RST#
        CPLD_EXT_GPIO_TP_RST,                   //Output level of TP_RST#
        CPLD_EXT_GPIO_LED_3V3_EN,               //Output level of LED_3V3_EN
        CPLD_EXT_GPIO_PS_2V85_EN,               //Output level of PS_2V85_EN
        CPLD_EXT_GPIO_MDM_DEBUG_SEL,            //Output level of MDM_DEBUG_SEL
        CPLD_EXT_GPIO_PS_HOLD_EN,

/*
 *  (GPO 9 ~ 16)
 */
        CPLD_EXT_GPIO_AP2MDM_MODE1 =9,          //Output level of AP2MDM_MODE1#
        CPLD_EXT_GPIO_AP2MDM_MODE2,             //Output level of AP2MDM_MODE2#
        CPLD_EXT_GPIO_AP2MDM_MODE3,             //Output level of AP2MDM_MODE3#
        CPLD_EXT_GPIO_NFC_VEN,                  //Output level of NFC_VEN
        CPLD_EXT_GPIO_NFC_DL_MODE,              //Output level of NFC_DL_MODE
        CPLD_EXT_GPIO_CAM_A2V85_EN,             //Output level of CAM_A2V85_EN
        CPLD_EXT_GPIO_FRONT_CAM_RST,            //Output level of FRONT_CAM_RST#
        CPLD_EXT_GPIO_CAMIO_1V8_EN,             //Output level of CAMIO_1V8_EN
/*
 *  (GPO 17 ~ 24)
 */
        CPLD_EXT_GPIO_CAM_VCM2V85_EN=17,        //Output level of CAM_VCM2V85_EN
        CPLD_EXT_GPIO_CAM2_D1V2_EN,             //Output level of CAM2_D1V2_EN
        CPLD_EXT_GPIO_CAM_PWDN,                 //Output level of CAM_PWDN
        CPLD_EXT_GPIO_CAM1_VCM_PD,              //Output level of CAM1_VCM_PD
        CPLD_EXT_GPIO_RAW_RSTN,                 //Output level of RAW_RSTN
        CPLD_EXT_GPIO_RAW_1V8_EN,               //Output level of RAW_1V8_EN
        CPLD_EXT_GPIO_RAW_1V2_EN,               //Output level of RAW_1V2_EN
        CPLD_EXT_GPIO_CAM_SEL,                  //Output level of CAM_SEL

/*
 *  (GPO 25 ~ 32)
 */
        CPLD_EXT_GPIO_FLASH_EN=25,              //Output level of FLASH_EN
        CPLD_EXT_GPIO_TORCH_FLASH,              //Output level of TORCH_FLASH#
        CPLD_EXT_GPIO_QFUSE_1V8_EN,
        CPLD_EXT_GPIO_AUD_A3254_RST,            //Output level of AUD_A3254_RST#
        CPLD_EXT_GPIO_AUD_I2S_SW_SEL,           //Output level of AUD_I2S_SW_SEL
        CPLD_EXT_GPIO_AUD_SPK_RCV_SEL,          //Output level of AUD_SPK_RCV_SEL
        CPLD_EXT_GPIO_AUD_REV_EN,               //Output level of AUD_REV_EN
        CPLD_EXT_GPIO_AUD_MIC_SELECT,           //Output level of AUD_MIC_SELECT
/*
 *  (GPO 33 ~ 40)
 */
        CPLD_EXT_GPIO_AUD_HP_EN=33,             //Output level of AUD_HP_EN
        CPLD_EXT_GPIO_MIC_2V85_EN,              //Output level of MIC_2V85_EN
        CPLD_EXT_GPIO_GPS_ON_OFF,               //Output level of GPS_ON_OFF
        CPLD_EXT_GPIO_GPS_1V8_EN,               //Output level of GPS_1V8_EN
        CPLD_EXT_GPIO_WIFI_SHUTDOWN,            //Output level of WIFI_SHUTDOWN#
        CPLD_EXT_GPIO_BT_SHUTDOWN,              //Output level of BT_SHUTDOWN#
        CPLD_EXT_GPIO_HW_CHG_LED_OFF,           //Output level of HW_CHG_LED_OFF
        CPLD_EXT_GPIO_CDMA_RUIM_GSM_SIM_SW,     //Output level of CDMA_RUIM-GSM_SIM_SW#

/*
 *  (GPO 41 ~ 42)
 */
	CPLD_EXT_GPIO_EXT_USB_ID_OUTPUT,	//USB-ID for EVT, that is a GPIO pin.
	CPLD_EXT_GPIO_EXT_GPS_LNA_EN = CPLD_EXT_GPIO_EXT_USB_ID_OUTPUT, //Output level of EXT_GPS_LNA_EN for XA.
	CPLD_EXT_GPIO_GPS_2V85_EN,              //Output level of GPS_2V85_EN for XA.

/*
 *  (GPI 43 ~ 50)
 */
	CPLD_GPI_START,
        CPLD_EXT_GPIO_USB_ID_INPUT_LEVEL = CPLD_GPI_START,       //USB_ID input level
        CPLD_EXT_GPIO_CHG_INT_INPUT_LEVEL,      //CHG_INT# input level
        CPLD_EXT_GPIO_CHG_STAT_INPUT_LEVEL,     //CHG_STAT input level
        CPLD_EXT_GPIO_KEY_UP_INPUT_LEVEL,	//[XB] KEY_UP input level
        CPLD_EXT_GPIO_KEY_DW_INPUT_LEVEL,	//[XB] KEY_DW input level
        CPLD_EXT_GPIO_AUD_HP_IN_INPUT_LEVEL,    //AUD_HP_IN# input level
        CPLD_EXT_GPIO_REGION_ID_INPUT_LEVEL,    //REGION_ID input level
        CPLD_BIT7_RESERVED,
        CPLD_GPI_END = CPLD_BIT7_RESERVED,
/*
 *  GPIO MAX NUM
 */
	CPLD_EXT_GPIO_MAX,
/*
 *  Interrupt Mask
 */
        CPLD_INT_MASK_USB_ID,
        CPLD_INT_MASK_CHG_INT,
        CPLD_INT_MASK_CHG_STAT,
        CPLD_INT_MASK_AUD_HP_IN,

/*
 *  Interrupt Status
 */
        CPLD_INT_STATUS_USB_ID,
        CPLD_INT_STATUS_CHG_INT,
        CPLD_INT_STATUS_CHG_STAT,
        CPLD_INT_STATUS_AUD_HP_IN,
} cpld_gpio_pin_t;

/* cpld_gpio_read - return gpio level
 * @gpio_num: gpo number(1-40)
 * @return:
 * >=0 - gpio level
 * -1  - error - out of range of MAX_CPIO_NUM.
 */
int cpld_gpio_read(cpld_gpio_pin_t gpio_num);
int cpld_gpio_write(cpld_gpio_pin_t gpio_num, int value);
int cpld_gpio_config(cpld_gpio_pin_t gpio_num, cpld_dir_t dir);

#endif
